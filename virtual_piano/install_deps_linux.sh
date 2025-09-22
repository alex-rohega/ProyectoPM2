#!/bin/bash

# Script de instalación de dependencias para Linux (Ubuntu/Debian)
echo "=== Instalando dependencias para Virtual Piano en Linux ==="

# Actualizar repositorios
echo "Actualizando repositorios..."
sudo apt update

# Instalar dependencias del sistema
echo "Instalando dependencias del sistema..."
sudo apt install -y build-essential cmake pkg-config

# Instalar dependencias de audio
echo "Instalando RtAudio..."
sudo apt install -y librtaudio-dev

# Si no está disponible, compilar desde fuente
if ! dpkg -l | grep -q librtaudio-dev; then
    echo "Compilando RtAudio desde fuente..."
    cd /tmp
    git clone https://github.com/thestk/rtaudio.git
    cd rtaudio
    mkdir build && cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release
    make -j$(nproc)
    sudo make install
    cd /tmp && rm -rf rtaudio
fi

# Instalar GLFW
echo "Instalando GLFW..."
sudo apt install -y libglfw3-dev

# Instalar dependencias de audio del sistema
echo "Instalando librerías de audio del sistema..."
sudo apt install -y libasound2-dev libpulse-dev

# Instalar OpenGL
echo "Instalando OpenGL..."
sudo apt install -y libgl1-mesa-dev libglu1-mesa-dev

echo "=== Instalación completada ==="
echo "Ahora puedes ejecutar './build.sh' para compilar el proyecto"
