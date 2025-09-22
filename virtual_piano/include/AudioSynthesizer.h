#ifndef AUDIOSYNTHESIZER_H
#define AUDIOSYNTHESIZER_H

#include "Note.h"
#include "AudioEffects.h"
#include <map>
#include <memory>
#include <mutex>
#include <vector>

class AudioSynthesizer {
private:
    static constexpr double SAMPLE_RATE = 44100.0;
    static constexpr int MAX_POLYPHONY = 16;
    
    std::map<int, std::unique_ptr<Note>> activeNotes;
    std::mutex notesMutex;
    
    double masterVolume;
    WaveType currentWaveType;
    
    // Effects
    AudioEffects effects;
    
    // Note frequencies (C4 to B4)
    static const std::map<int, double> keyToFrequency;
    
    // Audio activity monitoring
    double activityLevel;
    double activitySmoothing;
    
public:
    AudioSynthesizer();
    ~AudioSynthesizer() = default;
    
    void triggerNote(int key);
    void releaseNote(int key);
    void releaseAllNotes();
    
    void setMasterVolume(double volume);
    void setWaveType(WaveType type);
    
    void enableReverb(bool enable) { effects.enableReverb(enable); }
    void enableChorus(bool enable) { effects.enableChorus(enable); }
    void enableDelay(bool enable) { effects.enableDelay(enable); }
    
    void setReverbLevel(double level) { effects.setReverbLevel(level); }
    void setChorusLevel(double level) { effects.setChorusLevel(level); }
    void setDelayLevel(double level) { effects.setDelayLevel(level); }
    
    double getMasterVolume() const { return masterVolume; }
    double getActivityLevel() const { return activityLevel; }
    WaveType getCurrentWaveType() const { return currentWaveType; }
    
    void generateSamples(float* outputBuffer, int nFrames);
    
private:
    void cleanupInactiveNotes();
    void updateActivityLevel(double sample);
};

#endif // AUDIOSYNTHESIZER_H
