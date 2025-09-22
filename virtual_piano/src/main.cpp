#include "VirtualPiano.h"
#include <iostream>

int main() {
    std::cout << "Initializing Virtual Piano..." << std::endl;
    
    VirtualPiano piano;
    
    if (!piano.initialize()) {
        std::cerr << "Failed to initialize piano" << std::endl;
        return -1;
    }
    
    std::cout << "Piano initialized successfully!" << std::endl;
    std::cout << "Starting main loop..." << std::endl;
    
    piano.run();
    
    std::cout << "Piano shutting down..." << std::endl;
    piano.cleanup();
    
    return 0;
}
