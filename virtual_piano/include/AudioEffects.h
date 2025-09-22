#ifndef AUDIOEFFECTS_H
#define AUDIOEFFECTS_H

#include <vector>
#include <cmath>

class AudioEffects {
private:
    // Reverb
    bool reverbEnabled;
    double reverbLevel;
    std::vector<double> reverbBuffer;
    int reverbIndex;
    static constexpr int REVERB_BUFFER_SIZE = 16384;  // Más grande para más reverb
    static constexpr double REVERB_DECAY = 0.6;       // Más decay para más duración
    
    // Chorus
    bool chorusEnabled;
    double chorusLevel;
    std::vector<double> chorusBuffer;
    int chorusIndex;
    double chorusPhase;
    static constexpr int CHORUS_BUFFER_SIZE = 2048;
    static constexpr double CHORUS_RATE = 0.5;
    static constexpr double CHORUS_DEPTH = 0.002;
    
    // Delay
    bool delayEnabled;
    double delayLevel;
    std::vector<double> delayBuffer;
    int delayIndex;
    static constexpr int DELAY_BUFFER_SIZE = 32768;    // Buffer más grande
    static constexpr double DELAY_TIME = 0.4;          // 400ms de delay (más notorio)
    static constexpr double DELAY_FEEDBACK = 0.6;     // Más feedback para más repeticiones
    
    double sampleRate;
    
public:
    AudioEffects(double sampleRate = 44100.0);
    ~AudioEffects() = default;
    
    void enableReverb(bool enable) { reverbEnabled = enable; }
    void enableChorus(bool enable) { chorusEnabled = enable; }
    void enableDelay(bool enable) { delayEnabled = enable; }
    
    void setReverbLevel(double level) { reverbLevel = std::max(0.0, std::min(1.0, level)); }
    void setChorusLevel(double level) { chorusLevel = std::max(0.0, std::min(1.0, level)); }
    void setDelayLevel(double level) { delayLevel = std::max(0.0, std::min(1.0, level)); }
    
    double processEffects(double input);
    
private:
    double processReverb(double input);
    double processChorus(double input);
    double processDelay(double input);
};

#endif // AUDIOEFFECTS_H
