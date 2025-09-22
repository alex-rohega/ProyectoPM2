#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <GLFW/glfw3.h>
#include <map>
#include <string>
#include <vector>

struct KeyVisual {
    bool isPressed;
    bool isBlackKey;
    double x, y, width, height;
    std::string label;
    double pressTime;
};

class Visualizer {
private:
    GLFWwindow* window;
    
    // Piano key visualization
    std::map<int, KeyVisual> keys;
    
    // UI elements
    double volumeLevel;
    double activityLevel;
    
    // Window dimensions
    int windowWidth, windowHeight;
    
    // Colors
    struct Color {
        float r, g, b, a;
        Color(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}
    };
    
    static const Color WHITE_KEY_COLOR;
    static const Color BLACK_KEY_COLOR;
    static const Color PRESSED_KEY_COLOR;
    static const Color BACKGROUND_COLOR;
    static const Color TEXT_COLOR;
    
public:
    Visualizer(GLFWwindow* win);
    ~Visualizer() = default;
    
    void initialize();
    void render();
    void updateKeyState(int key, bool pressed);
    void updateVolumeLevel(double volume);
    void updateActivityLevel(double activity);
    
private:
    void setupKeys();
    void renderPiano();
    void renderVolumeIndicator();
    void renderActivityMeter();
    void renderInfo();
    void renderRectangle(double x, double y, double width, double height, const Color& color);
    void renderText(const std::string& text, double x, double y, const Color& color);
    void renderTextScaled(const std::string& text, double x, double y, const Color& color, double scale);
    void renderArrowUp(double cx, double cy, double size, const Color& color);
    void renderArrowDown(double cx, double cy, double size, const Color& color);
    
    // Text rendering uses an internal 5x7 bitmap font
    
    // Key mapping
    std::string getKeyLabel(int glfwKey);
    bool isBlackKey(int glfwKey);
};

#endif // VISUALIZER_H
