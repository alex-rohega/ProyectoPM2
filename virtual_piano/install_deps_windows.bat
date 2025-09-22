@echo off
REM Script de instalación de dependencias para Windows
echo === Instalando dependencias para Virtual Piano en Windows ===

REM Verificar si vcpkg está instalado
where vcpkg >nul 2>nul
if errorlevel 1 (
    echo Error: vcpkg no está instalado o no está en el PATH
    echo Por favor instala vcpkg desde https://github.com/Microsoft/vcpkg
    echo Y agrega vcpkg.exe al PATH del sistema
    pause
    exit /b 1
)

REM Instalar dependencias usando vcpkg
echo Instalando RtAudio...
vcpkg install rtaudio:x64-windows

echo Instalando GLFW...
vcpkg install glfw3:x64-windows

echo Instalando OpenGL...
vcpkg install opengl:x64-windows

REM Verificar que CMake esté instalado
where cmake >nul 2>nul
if errorlevel 1 (
    echo Error: CMake no está instalado
    echo Por favor instala CMake desde https://cmake.org/download/
    pause
    exit /b 1
)

echo === Instalación completada ===
echo Ahora puedes ejecutar 'build.bat' para compilar el proyecto
pause
