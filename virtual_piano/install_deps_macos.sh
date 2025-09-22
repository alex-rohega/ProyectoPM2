#!/bin/bash

# Script de instalación de dependencias para macOS
echo "=== Instalando dependencias para Virtual Piano en macOS ==="

# Verificar si Homebrew está instalado
if ! command -v brew &> /dev/null; then
    echo "Error: Homebrew no está instalado. Por favor instálalo desde https://brew.sh/"
    exit 1
fi

# Actualizar Homebrew
echo "Actualizando Homebrew..."
brew update

# Instalar dependencias
echo "Instalando RtAudio..."
brew install rtaudio

echo "Instalando GLFW..."
brew install glfw

echo "Instalando CMake..."
brew install cmake

echo "Instalando pkg-config..."
brew install pkg-config

# Verificar instalaciones
echo "Verificando instalaciones..."
echo "RtAudio: $(brew list rtaudio 2>/dev/null && echo 'OK' || echo 'FAILED')"
echo "GLFW: $(brew list glfw 2>/dev/null && echo 'OK' || echo 'FAILED')"
echo "CMake: $(cmake --version 2>/dev/null && echo 'OK' || echo 'FAILED')"
echo "pkg-config: $(pkg-config --version 2>/dev/null && echo 'OK' || echo 'FAILED')"

echo "=== Instalación completada ==="
echo "Ahora puedes ejecutar './build.sh' para compilar el proyecto"
