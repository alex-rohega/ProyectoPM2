#include "AudioSynthesizer.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Note frequencies in Hz (C4 to B4, then extended)
const std::map<int, double> AudioSynthesizer::keyToFrequency = {
    {0, 261.63},   // C4
    {1, 277.18},   // C#4
    {2, 293.66},   // D4
    {3, 311.13},   // D#4
    {4, 329.63},   // E4
    {5, 349.23},   // F4
    {6, 369.99},   // F#4
    {7, 392.00},   // G4
    {8, 415.30},   // G#4
    {9, 440.00},   // A4
    {10, 466.16},  // A#4
    {11, 493.88},  // B4
    // Extended range
    {12, 523.25},  // C5
    {13, 554.37},  // C#5
    {14, 587.33},  // D5
    {15, 622.25},  // D#5
    {16, 659.25},  // E5
    {17, 698.46},  // F5
    {18, 739.99},  // F#5
    {19, 783.99},  // G5
    {20, 830.61},  // G#5
    {21, 880.00},  // A5
    {22, 932.33},  // A#5
    {23, 987.77},  // B5
    // Lower octave
    {-12, 130.81}, // C3
    {-11, 138.59}, // C#3
    {-10, 146.83}, // D3
    {-9, 155.56},  // D#3
    {-8, 164.81},  // E3
    {-7, 174.61},  // F3
    {-6, 185.00},  // F#3
    {-5, 196.00},  // G3
    {-4, 207.65},  // G#3
    {-3, 220.00},  // A3
    {-2, 233.08},  // A#3
    {-1, 246.94}   // B3
};

AudioSynthesizer::AudioSynthesizer() 
    : masterVolume(0.7), currentWaveType(WaveType::SINE), 
      activityLevel(0.0), activitySmoothing(0.95) {
}

void AudioSynthesizer::triggerNote(int key) {
    std::lock_guard<std::mutex> lock(notesMutex);
    
    auto freqIt = keyToFrequency.find(key);
    if (freqIt == keyToFrequency.end()) {
        return;
    }
    
    double frequency = freqIt->second;
    
    // Create new note
    auto note = std::make_unique<Note>(frequency, SAMPLE_RATE);
    note->setWaveType(currentWaveType);
    note->setADSR(0.05, 0.1, 0.6, 0.3);  // Attack, Decay, Sustain, Release
    note->trigger();
    
    activeNotes[key] = std::move(note);
}

void AudioSynthesizer::releaseNote(int key) {
    std::lock_guard<std::mutex> lock(notesMutex);
    
    auto it = activeNotes.find(key);
    if (it != activeNotes.end()) {
        it->second->release();
    }
}

void AudioSynthesizer::releaseAllNotes() {
    std::lock_guard<std::mutex> lock(notesMutex);
    
    for (auto& pair : activeNotes) {
        pair.second->release();
    }
}

void AudioSynthesizer::setMasterVolume(double volume) {
    masterVolume = std::max(0.0, std::min(1.0, volume));
}

void AudioSynthesizer::setWaveType(WaveType type) {
    std::lock_guard<std::mutex> lock(notesMutex);
    
    currentWaveType = type;
    
    // Update existing notes
    for (auto& pair : activeNotes) {
        pair.second->setWaveType(type);
    }
}

void AudioSynthesizer::generateSamples(float* outputBuffer, int nFrames) {
    std::lock_guard<std::mutex> lock(notesMutex);
    
    // Clear buffer
    for (int i = 0; i < nFrames * 2; ++i) {
        outputBuffer[i] = 0.0f;
    }
    
    if (activeNotes.empty()) {
        updateActivityLevel(0.0);
        return;
    }
    
    // Generate samples
    double maxSample = 0.0;
    
    for (int frame = 0; frame < nFrames; ++frame) {
        double leftSample = 0.0;
        double rightSample = 0.0;
        
        // Sum all active notes
        for (auto& pair : activeNotes) {
            double sample = pair.second->generateSample() * masterVolume;
            leftSample += sample;
            rightSample += sample;
        }
        
        // Apply effects
        leftSample = effects.processEffects(leftSample);
        rightSample = effects.processEffects(rightSample);
        
        // Soft clipping to prevent harsh distortion
        leftSample = tanh(leftSample * 0.7) * 0.9;
        rightSample = tanh(rightSample * 0.7) * 0.9;
        
        // Track maximum sample for activity level
        double sampleMagnitude = std::max(std::abs(leftSample), std::abs(rightSample));
        maxSample = std::max(maxSample, sampleMagnitude);
        
        // Output to buffer
        outputBuffer[frame * 2] = static_cast<float>(leftSample);
        outputBuffer[frame * 2 + 1] = static_cast<float>(rightSample);
    }
    
    // Update activity level
    updateActivityLevel(maxSample);
    
    // Cleanup inactive notes
    cleanupInactiveNotes();
}

void AudioSynthesizer::cleanupInactiveNotes() {
    auto it = activeNotes.begin();
    while (it != activeNotes.end()) {
        if (!it->second->isActive()) {
            it = activeNotes.erase(it);
        } else {
            ++it;
        }
    }
}

void AudioSynthesizer::updateActivityLevel(double sample) {
    // Smooth the activity level using exponential moving average
    activityLevel = activityLevel * activitySmoothing + sample * (1.0 - activitySmoothing);
}
