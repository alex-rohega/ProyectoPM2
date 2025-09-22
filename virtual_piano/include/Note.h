#ifndef NOTE_H
#define NOTE_H

#include <cmath>

enum class WaveType {
    SINE,
    TRIANGLE,
    SQUARE,
    SAWTOOTH
};

class Note {
private:
    double frequency;
    double phase;
    double amplitude;
    bool active;
    bool releasing;
    
    // ADSR Envelope parameters
    double attackTime;
    double decayTime;
    double sustainLevel;
    double releaseTime;
    
    // Current envelope state
    double currentTime;
    double releaseStartTime;
    double currentAmplitude;
    
    // Wave generation
    WaveType waveType;
    double sampleRate;
    
    // Harmonics for richer sound
    static constexpr int MAX_HARMONICS = 5;
    double harmonicAmplitudes[MAX_HARMONICS] = {1.0, 0.5, 0.3, 0.2, 0.1};
    
public:
    Note(double freq, double sampleRate = 44100.0);
    ~Note() = default;
    
    void trigger();
    void release();
    bool isActive() const { return active; }
    bool isReleasing() const { return releasing; }
    
    void setWaveType(WaveType type) { waveType = type; }
    void setAmplitude(double amp) { amplitude = amp; }
    void setADSR(double attack, double decay, double sustain, double release);
    
    double generateSample();
    void update(double deltaTime);
    
private:
    double generateWave(double phase, WaveType type);
    double calculateEnvelope();
};

#endif // NOTE_H
