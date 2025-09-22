@echo off
REM Script de compilación para Windows

echo === Compilando Virtual Piano ===

REM Crear directorio de build
if not exist build mkdir build
cd build

REM Configurar con CMake (usar vcpkg toolchain si está disponible)
echo Configurando proyecto con CMake...
if defined VCPKG_ROOT (
    cmake .. -DCMAKE_TOOLCHAIN_FILE=%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake -DCMAKE_BUILD_TYPE=Release
) else (
    cmake .. -DCMAKE_BUILD_TYPE=Release
)

if errorlevel 1 (
    echo Error: Falló la configuración de CMake
    echo Asegúrate de que todas las dependencias estén instaladas
    pause
    exit /b 1
)

REM Compilar
echo Compilando...
cmake --build . --config Release

if errorlevel 0 (
    echo === Compilación exitosa ===
    echo Ejecutable creado: .\build\Release\VirtualPiano.exe
    echo Para ejecutar: cd build\Release && VirtualPiano.exe
) else (
    echo Error: Falló la compilación
    pause
    exit /b 1
)

pause
