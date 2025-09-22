#include "AudioEffects.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

AudioEffects::AudioEffects(double sr) 
    : reverbEnabled(false), reverbLevel(0.6), reverbIndex(0),      // Reverb más fuerte
      chorusEnabled(false), chorusLevel(0.4), chorusIndex(0), chorusPhase(0.0),
      delayEnabled(false), delayLevel(0.7), delayIndex(0),         // Delay más fuerte
      sampleRate(sr) {
    
    // Initialize buffers
    reverbBuffer.resize(REVERB_BUFFER_SIZE, 0.0);
    chorusBuffer.resize(CHORUS_BUFFER_SIZE, 0.0);
    delayBuffer.resize(DELAY_BUFFER_SIZE, 0.0);
}

double AudioEffects::processEffects(double input) {
    double output = input;
    
    if (reverbEnabled) {
        output = processReverb(output);
    }
    
    if (chorusEnabled) {
        output = processChorus(output);
    }
    
    if (delayEnabled) {
        output = processDelay(output);
    }
    
    return output;
}

double AudioEffects::processReverb(double input) {
    // Reverb mejorado con múltiples delays para más realismo
    double delayed1 = reverbBuffer[reverbIndex];
    double delayed2 = reverbBuffer[(reverbIndex + REVERB_BUFFER_SIZE/3) % REVERB_BUFFER_SIZE];
    double delayed3 = reverbBuffer[(reverbIndex + 2*REVERB_BUFFER_SIZE/3) % REVERB_BUFFER_SIZE];
    
    // Mezcla de múltiples delays con diferentes decays
    double output = input + 
                   delayed1 * REVERB_DECAY * reverbLevel +
                   delayed2 * REVERB_DECAY * 0.7 * reverbLevel +
                   delayed3 * REVERB_DECAY * 0.5 * reverbLevel;
    
    // Store input with feedback más complejo
    reverbBuffer[reverbIndex] = input + 
                               delayed1 * REVERB_DECAY * 0.3 +
                               delayed2 * REVERB_DECAY * 0.2;
    
    reverbIndex = (reverbIndex + 1) % REVERB_BUFFER_SIZE;
    
    return output;
}

double AudioEffects::processChorus(double input) {
    // Variable delay line for chorus effect
    chorusPhase += 2.0 * M_PI * CHORUS_RATE / sampleRate;
    if (chorusPhase >= 2.0 * M_PI) {
        chorusPhase -= 2.0 * M_PI;
    }
    
    // Calculate delay offset
    double delayOffset = CHORUS_DEPTH * sin(chorusPhase) * sampleRate;
    int delaySamples = static_cast<int>(delayOffset);
    
    // Get delayed sample with linear interpolation
    int readIndex = (chorusIndex - delaySamples + CHORUS_BUFFER_SIZE) % CHORUS_BUFFER_SIZE;
    double delayedSample = chorusBuffer[readIndex];
    
    // Store current input
    chorusBuffer[chorusIndex] = input;
    chorusIndex = (chorusIndex + 1) % CHORUS_BUFFER_SIZE;
    
    // Mix original and delayed signal
    return input + delayedSample * chorusLevel;
}

double AudioEffects::processDelay(double input) {
    // Delay mejorado con múltiples taps para efecto más notorio
    int delaySamples1 = static_cast<int>(DELAY_TIME * sampleRate);
    int delaySamples2 = static_cast<int>(DELAY_TIME * 0.6 * sampleRate);  // Delay corto adicional
    
    // Get delayed samples
    int readIndex1 = (delayIndex - delaySamples1 + DELAY_BUFFER_SIZE) % DELAY_BUFFER_SIZE;
    int readIndex2 = (delayIndex - delaySamples2 + DELAY_BUFFER_SIZE) % DELAY_BUFFER_SIZE;
    
    double delayedSample1 = delayBuffer[readIndex1];
    double delayedSample2 = delayBuffer[readIndex2];
    
    // Store input with strong feedback para múltiples repeticiones
    delayBuffer[delayIndex] = input + 
                             delayedSample1 * DELAY_FEEDBACK +
                             delayedSample2 * DELAY_FEEDBACK * 0.3;
    
    delayIndex = (delayIndex + 1) % DELAY_BUFFER_SIZE;
    
    // Mix original and delayed signals - más dramático
    return input + delayedSample1 * delayLevel + delayedSample2 * delayLevel * 0.5;
}
