#include "Visualizer.h"
#include <iostream>
#include <sstream>
#include <iomanip>

// Color definitions
const Visualizer::Color Visualizer::WHITE_KEY_COLOR(0.9f, 0.9f, 0.9f);
const Visualizer::Color Visualizer::BLACK_KEY_COLOR(0.2f, 0.2f, 0.2f);
const Visualizer::Color Visualizer::PRESSED_KEY_COLOR(0.3f, 0.6f, 1.0f);
const Visualizer::Color Visualizer::BACKGROUND_COLOR(0.1f, 0.1f, 0.15f);
const Visualizer::Color Visualizer::TEXT_COLOR(1.0f, 1.0f, 1.0f); // Blanco brillante para mejor contraste

Visualizer::Visualizer(GLFWwindow* win) 
    : window(win), volumeLevel(0.7), activityLevel(0.0),
      windowWidth(800), windowHeight(400) {
}

void Visualizer::initialize() {
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    setupKeys();
}

void Visualizer::setupKeys() {
    // Define key positions and labels - SOLO UNA OCTAVA VISIBLE
    struct KeyInfo {
        int glfwKey;
        std::string label;
        bool isBlack;
        double x, width;
    };
    
    std::vector<KeyInfo> keyInfos = {
        // White keys - Una octava completa (C4 to B4) con más espacio
        {GLFW_KEY_A, "C4", false, 100, 80},
        {GLFW_KEY_S, "D4", false, 180, 80},
        {GLFW_KEY_D, "E4", false, 260, 80},
        {GLFW_KEY_F, "F4", false, 340, 80},
        {GLFW_KEY_G, "G4", false, 420, 80},
        {GLFW_KEY_H, "A4", false, 500, 80},
        {GLFW_KEY_J, "B4", false, 580, 80},
        
        // Black keys con más espacio
        {GLFW_KEY_W, "C#4", true, 140, 50},
        {GLFW_KEY_E, "D#4", true, 220, 50},
        {GLFW_KEY_T, "F#4", true, 380, 50},
        {GLFW_KEY_Y, "G#4", true, 460, 50},
        {GLFW_KEY_U, "A#4", true, 540, 50}
    };
    
    for (const auto& info : keyInfos) {
        KeyVisual key;
        key.isPressed = false;
        key.isBlackKey = info.isBlack;
        key.x = info.x;
        key.y = info.isBlack ? 150 : 200;
        key.width = info.width;
        key.height = info.isBlack ? 120 : 150;
        key.label = info.label;
        key.pressTime = 0.0;
        
        keys[info.glfwKey] = key;
    }
}

void Visualizer::render() {
    // Set background color then clear
    glClearColor(BACKGROUND_COLOR.r, BACKGROUND_COLOR.g, BACKGROUND_COLOR.b, BACKGROUND_COLOR.a);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Setup 2D rendering
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, windowWidth, windowHeight, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    renderPiano();
    renderVolumeIndicator();
    // Activity meter intentionally disabled
    // renderActivityMeter();
    renderInfo();
}

void Visualizer::renderPiano() {
    // Render white keys first
    for (auto& pair : keys) {
        if (!pair.second.isBlackKey) {
            Color color = pair.second.isPressed ? PRESSED_KEY_COLOR : WHITE_KEY_COLOR;
            renderRectangle(pair.second.x, pair.second.y, 
                           pair.second.width, pair.second.height, color);
            
            // Render key border
            glColor3f(0.0f, 0.0f, 0.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2d(pair.second.x, pair.second.y);
            glVertex2d(pair.second.x + pair.second.width, pair.second.y);
            glVertex2d(pair.second.x + pair.second.width, pair.second.y + pair.second.height);
            glVertex2d(pair.second.x, pair.second.y + pair.second.height);
            glEnd();
            
            // Render label centered, high contrast
            Color labelColor = pair.second.isPressed ? Color(1.0f, 1.0f, 0.0f, 1.0f) : Color(0.0f, 0.0f, 0.0f, 1.0f);
            double labelX = pair.second.x + pair.second.width * 0.5 - 12; // Centrado aproximado
            double labelY = pair.second.y + pair.second.height - 30;
            renderText(pair.second.label, labelX, labelY, labelColor);
        }
    }
    
    // Render black keys on top
    for (auto& pair : keys) {
        if (pair.second.isBlackKey) {
            Color color = pair.second.isPressed ? PRESSED_KEY_COLOR : BLACK_KEY_COLOR;
            renderRectangle(pair.second.x, pair.second.y, 
                           pair.second.width, pair.second.height, color);
            
            // Render label with high contrast on black key
            Color textColor = pair.second.isPressed ? Color(1.0f, 1.0f, 0.0f, 1.0f) : Color(1.0f, 1.0f, 1.0f, 1.0f);
            double labelX = pair.second.x + pair.second.width * 0.5 - 10; // Centrado aproximado
            double labelY = pair.second.y + pair.second.height - 28;
            renderText(pair.second.label, labelX, labelY, textColor);
        }
    }
}

void Visualizer::renderVolumeIndicator() {
    double x = 50;
    double y = 50;
    double width = 200;
    double height = 20;
    
    // Background
    renderRectangle(x, y, width, height, Color(0.3f, 0.3f, 0.3f));
    
    // Volume bar
    double volumeWidth = width * volumeLevel;
    Color volumeColor(0.2f + 0.6f * volumeLevel, 0.8f - 0.3f * volumeLevel, 0.2f);
    renderRectangle(x, y, volumeWidth, height, volumeColor);
    
    // Border
    glColor3f(0.6f, 0.6f, 0.6f);
    glBegin(GL_LINE_LOOP);
    glVertex2d(x, y);
    glVertex2d(x + width, y);
    glVertex2d(x + width, y + height);
    glVertex2d(x, y + height);
    glEnd();
    
    // Label (más pequeño y claro)
    std::ostringstream oss;
    oss << "Volumen: " << std::fixed << std::setprecision(0) << (volumeLevel * 100) << "%";
    renderTextScaled(oss.str(), x, y - 10, TEXT_COLOR, 2.0);
}

void Visualizer::renderActivityMeter() {
    // Ocultar la barra de actividad que causa confusión visual
    // (Esta función ahora está deshabilitada para simplificar la interfaz)
    return;
}

void Visualizer::renderInfo() {
    // Texto solicitado, pequeño y a la derecha
    double x = 260; // mover más a la derecha
    double y = 20;
    Color brightWhite(1.0f, 1.0f, 1.0f, 1.0f);

    renderTextScaled("Teclas: A W S E D F T G Y H U J", x, y, brightWhite, 2.2);
    y += 22;
    renderTextScaled("Vol: +/-", x, y, brightWhite, 2.2);
    y += 22;
    // Mostrar flechas para la octava (más visibles que ASCII)
    renderTextScaled("Oct:", x, y, brightWhite, 2.2);
    {
        double size = 7.0;
        double arrowY = y + 6; // centro vertical aprox junto al texto
        double arrowX = x + 100; // a la derecha de "Oct:"
        Color arrowColor(1.0f, 1.0f, 1.0f, 1.0f);
        renderArrowUp(arrowX, arrowY, size, arrowColor);
        renderTextScaled("/", arrowX + 12, y, brightWhite, 2.2);
        renderArrowDown(arrowX + 28, arrowY, size, arrowColor);
    }
    y += 22;
    renderTextScaled("Spc : Tipo", x, y, brightWhite, 2.2);
    y += 22;
    renderTextScaled("Rev: R", x, y, brightWhite, 2.2);
    y += 22;
    renderTextScaled("Coro: K", x, y, brightWhite, 2.2);
    y += 22;
    renderTextScaled("Delay : L", x, y, brightWhite, 2.2);
    y += 22;
    renderTextScaled("Exit : ESC", x, y, brightWhite, 2.2);
}

void Visualizer::renderRectangle(double x, double y, double width, double height, const Color& color) {
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_QUADS);
    glVertex2d(x, y);
    glVertex2d(x + width, y);
    glVertex2d(x + width, y + height);
    glVertex2d(x, y + height);
    glEnd();
}

void Visualizer::renderArrowUp(double cx, double cy, double size, const Color& color) {
    // Upward triangle (filled) with outline for contrast
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_TRIANGLES);
    glVertex2d(cx,              cy - size);
    glVertex2d(cx - size * 0.65, cy + size * 0.65);
    glVertex2d(cx + size * 0.65, cy + size * 0.65);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2d(cx,              cy - size);
    glVertex2d(cx - size * 0.65, cy + size * 0.65);
    glVertex2d(cx + size * 0.65, cy + size * 0.65);
    glEnd();
}

void Visualizer::renderArrowDown(double cx, double cy, double size, const Color& color) {
    // Downward triangle (filled) with outline for contrast
    glColor4f(color.r, color.g, color.b, color.a);
    glBegin(GL_TRIANGLES);
    glVertex2d(cx,              cy + size);
    glVertex2d(cx - size * 0.65, cy - size * 0.65);
    glVertex2d(cx + size * 0.65, cy - size * 0.65);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2d(cx,              cy + size);
    glVertex2d(cx - size * 0.65, cy - size * 0.65);
    glVertex2d(cx + size * 0.65, cy - size * 0.65);
    glEnd();
}

// --- Minimal internal 5x7 bitmap font for ASCII subset ---
static const unsigned char FONT5x7[96][7] = {
    // 32 ' '
    {0,0,0,0,0,0,0},
    // 33 '!'
    {0x04,0x04,0x04,0x04,0x00,0x00,0x04},
    // 34 '"'
    {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00},
    // 35 '#'
    {0x0A,0x1F,0x0A,0x0A,0x1F,0x0A,0x0A},
    // 36 '$'
    {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04},
    // 37 '%'
    {0x18,0x19,0x02,0x04,0x08,0x13,0x03},
    // 38 '&'
    {0x0C,0x12,0x14,0x08,0x15,0x12,0x0D},
    // 39 '\''
    {0x04,0x04,0x02,0x00,0x00,0x00,0x00},
    // 40 '('
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02},
    // 41 ')'
    {0x08,0x04,0x02,0x02,0x02,0x04,0x08},
    // 42 '*'
    {0x00,0x04,0x15,0x0E,0x15,0x04,0x00},
    // 43 '+'
    {0x00,0x04,0x04,0x1F,0x04,0x04,0x00},
    // 44 ','
    {0x00,0x00,0x00,0x00,0x04,0x04,0x02},
    // 45 '-'
    {0x00,0x00,0x00,0x1F,0x00,0x00,0x00},
    // 46 '.'
    {0x00,0x00,0x00,0x00,0x00,0x06,0x06},
    // 47 '/'
    {0x01,0x02,0x04,0x08,0x10,0x00,0x00},
    // 48 '0'
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E},
    // 49 '1'
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E},
    // 50 '2'
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F},
    // 51 '3'
    {0x1F,0x01,0x02,0x06,0x01,0x11,0x0E},
    // 52 '4'
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02},
    // 53 '5'
    {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E},
    // 54 '6'
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E},
    // 55 '7'
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08},
    // 56 '8'
    {0x0E,0x11,0x0E,0x11,0x11,0x11,0x0E},
    // 57 '9'
    {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C},
    // 58 ':'
    {0x00,0x06,0x06,0x00,0x06,0x06,0x00},
    // 59 ';'
    {0x00,0x06,0x06,0x00,0x06,0x06,0x02},
    // 60 '<'
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02},
    // 61 '='
    {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00},
    // 62 '>'
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08},
    // 63 '?'
    {0x0E,0x11,0x01,0x06,0x04,0x00,0x04},
    // 64 '@'
    {0x0E,0x11,0x01,0x0D,0x15,0x15,0x0E},
    // 65 'A'
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11},
    // 66 'B'
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E},
    // 67 'C'
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E},
    // 68 'D'
    {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C},
    // 69 'E'
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F},
    // 70 'F'
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10},
    // 71 'G'
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0E},
    // 72 'H'
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11},
    // 73 'I'
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E},
    // 74 'J'
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0C},
    // 75 'K'
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11},
    // 76 'L'
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F},
    // 77 'M'
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11},
    // 78 'N'
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11},
    // 79 'O'
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E},
    // 80 'P'
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10},
    // 81 'Q'
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D},
    // 82 'R'
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11},
    // 83 'S'
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E},
    // 84 'T'
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04},
    // 85 'U'
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E},
    // 86 'V'
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04},
    // 87 'W'
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11},
    // 88 'X'
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11},
    // 89 'Y'
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04},
    // 90 'Z'
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F},
};

static void drawGlyph5x7(double x, double y, char c, float r, float g, float b, float a, double scale = 2.0) {
    if (c < 32 || c > 127) return;
    const unsigned char* rows = FONT5x7[c - 32];
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    for (int r = 0; r < 7; ++r) {
        unsigned char bits = rows[r];
        for (int col = 0; col < 5; ++col) {
            if (bits & (1 << (4 - col))) {
                double px = x + col * scale;
                double py = y + r * scale;
                glVertex2d(px, py);
                glVertex2d(px + scale, py);
                glVertex2d(px + scale, py + scale);
                glVertex2d(px, py + scale);
            }
        }
    }
    glEnd();
}

// (old text helpers removed)

void Visualizer::renderText(const std::string& text, double x, double y, const Color& color) {
    // Render simple drop shadow for contrast, then the text
    const double scale = 3.0;           // Make text clearly readable
    const double advance = 6.0 * scale; // 5px glyph + 1px spacing
    double cx = x;
    double cy = y;

    // Shadow pass (offset by 1px)
    for (char c : text) {
        if (c == '\n') { cx = x; cy += 8.0 * scale; continue; }
        drawGlyph5x7(cx + 1, cy + 1, c, 0.0f, 0.0f, 0.0f, color.a, scale);
        cx += advance;
    }

    // Foreground pass
    cx = x;
    cy = y;
    for (char c : text) {
        if (c == '\n') { cx = x; cy += 8.0 * scale; continue; }
        drawGlyph5x7(cx, cy, c, color.r, color.g, color.b, color.a, scale);
        cx += advance;
    }
}

void Visualizer::renderTextScaled(const std::string& text, double x, double y, const Color& color, double scale) {
    const double advance = 6.0 * scale; // 5px glyph + 1px spacing
    double cx = x;
    double cy = y;
    // Shadow pass
    for (char c : text) {
        if (c == '\n') { cx = x; cy += 8.0 * scale; continue; }
        drawGlyph5x7(cx + 1, cy + 1, c, 0.0f, 0.0f, 0.0f, color.a, scale);
        cx += advance;
    }
    // Foreground pass
    cx = x; cy = y;
    for (char c : text) {
        if (c == '\n') { cx = x; cy += 8.0 * scale; continue; }
        drawGlyph5x7(cx, cy, c, color.r, color.g, color.b, color.a, scale);
        cx += advance;
    }
}

void Visualizer::updateKeyState(int key, bool pressed) {
    auto it = keys.find(key);
    if (it != keys.end()) {
        it->second.isPressed = pressed;
        if (pressed) {
            it->second.pressTime = glfwGetTime();
        }
    }
}

void Visualizer::updateVolumeLevel(double volume) {
    volumeLevel = volume;
}

void Visualizer::updateActivityLevel(double activity) {
    activityLevel = activity;
}

std::string Visualizer::getKeyLabel(int glfwKey) {
    // This would return the appropriate label for each key
    return "?";
}

bool Visualizer::isBlackKey(int glfwKey) {
    const std::vector<int> blackKeys = {
        GLFW_KEY_W, GLFW_KEY_E, GLFW_KEY_T, GLFW_KEY_Y, GLFW_KEY_U,
        GLFW_KEY_2, GLFW_KEY_3, GLFW_KEY_5, GLFW_KEY_6, GLFW_KEY_7
    };
    
    return std::find(blackKeys.begin(), blackKeys.end(), glfwKey) != blackKeys.end();
}

// (old text helpers removed)
