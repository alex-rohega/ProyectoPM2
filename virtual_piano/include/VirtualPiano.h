#ifndef VIRTUALPIANO_H
#define VIRTUALPIANO_H

#include <GLFW/glfw3.h>
#include <rtaudio/RtAudio.h>
#include <memory>
#include <map>

#include "AudioSynthesizer.h"
#include "Visualizer.h"

class VirtualPiano {
private:
    GLFWwindow* window;
    RtAudio audio;
    
    std::unique_ptr<AudioSynthesizer> synthesizer;
    std::unique_ptr<Visualizer> visualizer;
    
    // Window properties
    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int WINDOW_HEIGHT = 400;
    
    // Audio properties
    static constexpr unsigned int SAMPLE_RATE = 44100;
    static constexpr unsigned int BUFFER_FRAMES = 256;
    static constexpr unsigned int N_CHANNELS = 2;
    
    // Key mapping (GLFW keys to piano keys)
    static const std::map<int, int> keyMapping;
    
    // Control keys
    static constexpr int VOLUME_UP_KEY = GLFW_KEY_EQUAL;    // '+' key
    static constexpr int VOLUME_DOWN_KEY = GLFW_KEY_MINUS;  // '-' key
    static constexpr int OCTAVE_UP_KEY = GLFW_KEY_UP;
    static constexpr int OCTAVE_DOWN_KEY = GLFW_KEY_DOWN;
    
    // Wave type cycling
    static constexpr int WAVE_CYCLE_KEY = GLFW_KEY_SPACE;
    
    // Effect controls
    static constexpr int REVERB_KEY = GLFW_KEY_R;
    static constexpr int CHORUS_KEY = GLFW_KEY_K;  // Cambiar de C a K
    static constexpr int DELAY_KEY = GLFW_KEY_L;   // Cambiar de V a L
    
    // State
    int currentOctave;
    bool running;
    
public:
    VirtualPiano();
    ~VirtualPiano();
    
    bool initialize();
    void run();
    void cleanup();
    
    // Static callback wrappers
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void windowSizeCallback(GLFWwindow* window, int width, int height);
    static int audioCallback(void* outputBuffer, void* inputBuffer, unsigned int nFrames,
                           double streamTime, RtAudioStreamStatus status, void* userData);
    
private:
    void handleKeyInput(int key, int action);
    void handleControlKey(int key, int action);
    int mapKeyToNote(int glfwKey);
    void updateVisualization();
    
    void printControls();
    void printStatus();
};

#endif // VIRTUALPIANO_H
