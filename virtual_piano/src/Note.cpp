#include "Note.h"
#include <algorithm>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Note::Note(double freq, double sr) 
    : frequency(freq), phase(0.0), amplitude(0.7), active(false), releasing(false),
      attackTime(0.05), decayTime(0.1), sustainLevel(0.6), releaseTime(0.3),
      currentTime(0.0), releaseStartTime(0.0), currentAmplitude(0.0),
      waveType(WaveType::SINE), sampleRate(sr) {
}

void Note::trigger() {
    active = true;
    releasing = false;
    currentTime = 0.0;
    currentAmplitude = 0.0;
    phase = 0.0;
}

void Note::release() {
    if (active && !releasing) {
        releasing = true;
        releaseStartTime = currentTime;
    }
}

void Note::setADSR(double attack, double decay, double sustain, double release) {
    attackTime = std::max(0.001, attack);
    decayTime = std::max(0.001, decay);
    sustainLevel = std::max(0.0, std::min(1.0, sustain));
    releaseTime = std::max(0.001, release);
}

double Note::generateSample() {
    if (!active) return 0.0;
    
    // Generate basic wave with harmonics
    double sample = 0.0;
    double currentPhase = phase;
    
    for (int harmonic = 1; harmonic <= MAX_HARMONICS; ++harmonic) {
        double harmonicFreq = frequency * harmonic;
        double harmonicAmp = harmonicAmplitudes[harmonic - 1];
        
        sample += generateWave(currentPhase * harmonic, waveType) * harmonicAmp;
    }
    
    // Normalize
    sample *= 0.3; // Reduce amplitude to prevent clipping with harmonics
    
    // Apply envelope
    double envelope = calculateEnvelope();
    sample *= envelope * amplitude;
    
    // Update phase
    phase += 2.0 * M_PI * frequency / sampleRate;
    if (phase >= 2.0 * M_PI) {
        phase -= 2.0 * M_PI;
    }
    
    // Update time
    currentTime += 1.0 / sampleRate;
    
    // Check if note should be deactivated
    if (releasing && envelope <= 0.001) {
        active = false;
    }
    
    return sample;
}

void Note::update(double deltaTime) {
    currentTime += deltaTime;
}

double Note::generateWave(double ph, WaveType type) {
    switch (type) {
        case WaveType::SINE:
            return sin(ph);
            
        case WaveType::TRIANGLE: {
            double normalizedPhase = fmod(ph, 2.0 * M_PI) / (2.0 * M_PI);
            if (normalizedPhase < 0.25) {
                return 4.0 * normalizedPhase;
            } else if (normalizedPhase < 0.75) {
                return 2.0 - 4.0 * normalizedPhase;
            } else {
                return 4.0 * normalizedPhase - 4.0;
            }
        }
        
        case WaveType::SQUARE:
            return (sin(ph) >= 0.0) ? 1.0 : -1.0;
            
        case WaveType::SAWTOOTH: {
            double normalizedPhase = fmod(ph, 2.0 * M_PI) / (2.0 * M_PI);
            return 2.0 * normalizedPhase - 1.0;
        }
    }
    return 0.0;
}

double Note::calculateEnvelope() {
    if (!active) return 0.0;
    
    if (!releasing) {
        // Attack phase
        if (currentTime <= attackTime) {
            currentAmplitude = currentTime / attackTime;
            return currentAmplitude;
        }
        // Decay phase
        else if (currentTime <= attackTime + decayTime) {
            double decayProgress = (currentTime - attackTime) / decayTime;
            currentAmplitude = 1.0 - decayProgress * (1.0 - sustainLevel);
            return currentAmplitude;
        }
        // Sustain phase
        else {
            currentAmplitude = sustainLevel;
            return currentAmplitude;
        }
    } else {
        // Release phase
        double releaseProgress = (currentTime - releaseStartTime) / releaseTime;
        if (releaseProgress >= 1.0) {
            currentAmplitude = 0.0;
            return 0.0;
        }
        currentAmplitude = sustainLevel * (1.0 - releaseProgress);
        return currentAmplitude;
    }
}
