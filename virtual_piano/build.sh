#!/bin/bash

# Script de compilación para Unix (Linux/macOS)
echo "=== Compilando Virtual Piano ==="

# Crear directorio de build
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Configurar con CMake
echo "Configurando proyecto con CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

if [ $? -ne 0 ]; then
    echo "Error: Falló la configuración de CMake"
    echo "Asegúrate de que todas las dependencias estén instaladas"
    exit 1
fi

# Compilar
echo "Compilando..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

if [ $? -eq 0 ]; then
    echo "=== Compilación exitosa ==="
    echo "Ejecutable creado: ./build/VirtualPiano"
    echo "Para ejecutar: cd build && ./VirtualPiano"
else
    echo "Error: Falló la compilación"
    exit 1
fi
