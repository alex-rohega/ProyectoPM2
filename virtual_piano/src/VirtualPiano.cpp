#include "VirtualPiano.h"
#include <iostream>
#include <cmath>

// Key mapping from QWERTY to piano keys - SOLO OCTAVA VISIBLE
const std::map<int, int> VirtualPiano::keyMapping = {
    // Solo la octava principal (C4 to B4) que se muestra visualmente
    {GLFW_KEY_A, 0},   // C4
    {GLFW_KEY_W, 1},   // C#4
    {GLFW_KEY_S, 2},   // D4
    {GLFW_KEY_E, 3},   // D#4
    {GLFW_KEY_D, 4},   // E4
    {GLFW_KEY_F, 5},   // F4
    {GLFW_KEY_T, 6},   // F#4
    {GLFW_KEY_G, 7},   // G4
    {GLFW_KEY_Y, 8},   // G#4
    {GLFW_KEY_H, 9},   // A4
    {GLFW_KEY_U, 10},  // A#4
    {GLFW_KEY_J, 11}   // B4
    
    // Teclas adicionales desactivadas para simplificar interfaz
    // Se pueden reactivar cambiando octavas con +/-
};

VirtualPiano::VirtualPiano() : window(nullptr), currentOctave(4), running(false) {
    synthesizer = std::make_unique<AudioSynthesizer>();
}

VirtualPiano::~VirtualPiano() {
    cleanup();
}

bool VirtualPiano::initialize() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    // Create window
    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Virtual Piano", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    // Set context and callbacks
    glfwMakeContextCurrent(window);
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetWindowSizeCallback(window, windowSizeCallback);
    
    // Initialize visualizer
    visualizer = std::make_unique<Visualizer>(window);
    visualizer->initialize();
    
    // Initialize RtAudio
    if (audio.getDeviceCount() < 1) {
        std::cerr << "No audio devices found!" << std::endl;
        return false;
    }
    
    // Configure RtAudio stream
    RtAudio::StreamParameters parameters;
    parameters.deviceId = audio.getDefaultOutputDevice();
    parameters.nChannels = N_CHANNELS;
    parameters.firstChannel = 0;
    
    RtAudio::StreamOptions options;
    options.flags = RTAUDIO_SCHEDULE_REALTIME;
    
    unsigned int bufferFrames = BUFFER_FRAMES;
    
    try {
        audio.openStream(&parameters, nullptr, RTAUDIO_FLOAT32,
                        SAMPLE_RATE, &bufferFrames, &audioCallback, this, &options);
        audio.startStream();
    } catch (RtAudioErrorType& error) {
        std::cerr << "RtAudio error: " << audio.getErrorText() << std::endl;
        return false;
    }
    
    printControls();
    return true;
}

void VirtualPiano::run() {
    running = true;
    
    while (running && !glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // Update visualization
        updateVisualization();
        
        // Render
        visualizer->render();
        glfwSwapBuffers(window);
        
        // Small delay to prevent high CPU usage
        glfwWaitEventsTimeout(0.016); // ~60 FPS
    }
}

void VirtualPiano::cleanup() {
    if (audio.isStreamOpen()) {
        try {
            audio.stopStream();
            audio.closeStream();
        } catch (RtAudioErrorType& error) {
            std::cerr << "Error closing audio stream: " << audio.getErrorText() << std::endl;
        }
    }
    
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    
    glfwTerminate();
}

void VirtualPiano::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    VirtualPiano* piano = static_cast<VirtualPiano*>(glfwGetWindowUserPointer(window));
    piano->handleKeyInput(key, action);
}

void VirtualPiano::windowSizeCallback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int VirtualPiano::audioCallback(void* outputBuffer, void* inputBuffer, unsigned int nFrames,
                               double streamTime, RtAudioStreamStatus status, void* userData) {
    VirtualPiano* piano = static_cast<VirtualPiano*>(userData);
    float* buffer = static_cast<float*>(outputBuffer);
    
    piano->synthesizer->generateSamples(buffer, nFrames);
    
    return 0;
}

void VirtualPiano::handleKeyInput(int key, int action) {
    // Exit on ESC
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        running = false;
        return;
    }
    
    // Handle control keys
    handleControlKey(key, action);
    
    // Handle piano keys
    int noteIndex = mapKeyToNote(key);
    if (noteIndex >= 0) {
        if (action == GLFW_PRESS) {
            synthesizer->triggerNote(noteIndex);
            visualizer->updateKeyState(key, true);
        } else if (action == GLFW_RELEASE) {
            synthesizer->releaseNote(noteIndex);
            visualizer->updateKeyState(key, false);
        }
    }
}

void VirtualPiano::handleControlKey(int key, int action) {
    if (action != GLFW_PRESS) return;
    
    switch (key) {
        case VOLUME_UP_KEY: {
            double currentVolume = synthesizer->getMasterVolume();
            synthesizer->setMasterVolume(std::min(1.0, currentVolume + 0.1));
            printStatus();
            break;
        }
        case VOLUME_DOWN_KEY: {
            double currentVolume = synthesizer->getMasterVolume();
            synthesizer->setMasterVolume(std::max(0.0, currentVolume - 0.1));
            printStatus();
            break;
        }
        case OCTAVE_UP_KEY:
            currentOctave = std::min(7, currentOctave + 1);
            std::cout << "Octave: " << currentOctave << std::endl;
            break;
        case OCTAVE_DOWN_KEY:
            currentOctave = std::max(1, currentOctave - 1);
            std::cout << "Octave: " << currentOctave << std::endl;
            break;
        case WAVE_CYCLE_KEY: {
            static int waveIndex = 0;
            WaveType waves[] = {WaveType::SINE, WaveType::TRIANGLE, WaveType::SQUARE, WaveType::SAWTOOTH};
            waveIndex = (waveIndex + 1) % 4;
            synthesizer->setWaveType(waves[waveIndex]);
            
            const char* waveNames[] = {"Sine", "Triangle", "Square", "Sawtooth"};
            std::cout << "Wave type: " << waveNames[waveIndex] << std::endl;
            break;
        }
        case REVERB_KEY: {
            static bool reverbOn = false;
            reverbOn = !reverbOn;
            synthesizer->enableReverb(reverbOn);
            std::cout << "Reverb (Eco Espacial): " << (reverbOn ? "ON - Efecto dramático!" : "OFF") << std::endl;
            break;
        }
        case CHORUS_KEY: {
            static bool chorusOn = false;
            chorusOn = !chorusOn;
            synthesizer->enableChorus(chorusOn);
            std::cout << "Chorus: " << (chorusOn ? "ON" : "OFF") << std::endl;
            break;
        }
        case DELAY_KEY: {
            static bool delayOn = false;
            delayOn = !delayOn;
            synthesizer->enableDelay(delayOn);
            std::cout << "Delay (Eco Temporal): " << (delayOn ? "ON - Repeticiones múltiples!" : "OFF") << std::endl;
            break;
        }
    }
}

int VirtualPiano::mapKeyToNote(int glfwKey) {
    auto it = keyMapping.find(glfwKey);
    if (it != keyMapping.end()) {
        return it->second + (currentOctave - 4) * 12;
    }
    return -1;
}

void VirtualPiano::updateVisualization() {
    visualizer->updateVolumeLevel(synthesizer->getMasterVolume());
    visualizer->updateActivityLevel(synthesizer->getActivityLevel());
}

void VirtualPiano::printControls() {
    std::cout << "\n=== VIRTUAL PIANO CONTROLS ===" << std::endl;
    std::cout << "Teclas del Piano (C4-B4):" << std::endl;
    std::cout << "  A W S E D F T G Y H U J" << std::endl;
    std::cout << "\nControles:" << std::endl;
    std::cout << "  +/-     : Volume up/down" << std::endl;
    std::cout << "  ↑/↓     : Octave up/down" << std::endl;
    std::cout << "  SPACE   : Cycle wave types" << std::endl;
    std::cout << "  R       : Toggle reverb" << std::endl;
    std::cout << "  K       : Toggle chorus" << std::endl;
    std::cout << "  L       : Toggle delay" << std::endl;
    std::cout << "  ESC     : Exit" << std::endl;
    std::cout << "\nUsa las flechas ↑/↓ para cambiar octavas!" << std::endl;
    std::cout << "===============================" << std::endl;
}

void VirtualPiano::printStatus() {
    std::cout << "Volume: " << (int)(synthesizer->getMasterVolume() * 100) << "%" << std::endl;
}
