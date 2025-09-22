cmake_minimum_required(VERSION 3.16)
project(VirtualPiano VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)

# RtAudio using pkg-config
pkg_check_modules(RTAUDIO REQUIRED rtaudio)

# RtAudio fallback manual search
if(NOT RTAUDIO_FOUND)
    find_path(RTAUDIO_INCLUDE_DIR 
        NAMES RtAudio.h rtaudio/RtAudio.h
        HINTS
        /usr/local/include
        /usr/include
        /opt/homebrew/include
        ${CMAKE_PREFIX_PATH}/include
    )

    find_library(RTAUDIO_LIBRARY
        NAMES rtaudio RtAudio
        HINTS
        /usr/local/lib
        /usr/lib
        /opt/homebrew/lib
        ${CMAKE_PREFIX_PATH}/lib
    )
    
    if(RTAUDIO_INCLUDE_DIR AND RTAUDIO_LIBRARY)
        set(RTAUDIO_FOUND TRUE)
        set(RTAUDIO_LIBRARIES ${RTAUDIO_LIBRARY})
        set(RTAUDIO_INCLUDE_DIRS ${RTAUDIO_INCLUDE_DIR})
    endif()
endif()

# GLFW
find_package(glfw3 QUIET)
if(NOT glfw3_FOUND)
    find_path(GLFW_INCLUDE_DIR GLFW/glfw3.h
        HINTS
        /usr/local/include
        /usr/include
        /opt/homebrew/include
        ${CMAKE_PREFIX_PATH}/include
    )
    
    find_library(GLFW_LIBRARY
        NAMES glfw glfw3
        HINTS
        /usr/local/lib
        /usr/lib
        /opt/homebrew/lib
        ${CMAKE_PREFIX_PATH}/lib
    )
endif()

# OpenGL
find_package(OpenGL REQUIRED)

# Platform-specific libraries
if(APPLE)
    find_library(COREAUDIO_LIBRARY CoreAudio)
    find_library(COREFOUNDATION_LIBRARY CoreFoundation)
    find_library(AUDIOUNIT_LIBRARY AudioUnit)
    find_library(AUDIOTOOLBOX_LIBRARY AudioToolbox)
    find_library(COCOA_LIBRARY Cocoa)
    find_library(IOKIT_LIBRARY IOKit)
    set(PLATFORM_LIBRARIES
        ${COREAUDIO_LIBRARY}
        ${COREFOUNDATION_LIBRARY}
        ${AUDIOUNIT_LIBRARY}
        ${AUDIOTOOLBOX_LIBRARY}
        ${COCOA_LIBRARY}
        ${IOKIT_LIBRARY}
    )
elseif(WIN32)
    set(PLATFORM_LIBRARIES winmm ole32 dsound)
elseif(UNIX)
    pkg_check_modules(ALSA REQUIRED alsa)
    pkg_check_modules(PULSE REQUIRED libpulse)
    set(PLATFORM_LIBRARIES ${ALSA_LIBRARIES} ${PULSE_LIBRARIES} pthread)
endif()

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${RTAUDIO_INCLUDE_DIRS}
    ${GLFW_INCLUDE_DIR}
    ${OPENGL_INCLUDE_DIRS}
)

# Source files
set(SOURCES
    src/main.cpp
    src/VirtualPiano.cpp
    src/AudioSynthesizer.cpp
    src/Note.cpp
    src/AudioEffects.cpp
    src/Visualizer.cpp
)

# Headers
set(HEADERS
    include/VirtualPiano.h
    include/AudioSynthesizer.h
    include/Note.h
    include/AudioEffects.h
    include/Visualizer.h
)

# Create executable
add_executable(VirtualPiano ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(VirtualPiano
    ${RTAUDIO_LIBRARIES}
    ${OPENGL_LIBRARIES}
    ${PLATFORM_LIBRARIES}
)

if(glfw3_FOUND)
    target_link_libraries(VirtualPiano glfw)
else()
    target_link_libraries(VirtualPiano ${GLFW_LIBRARY})
endif()

# Compiler-specific options
if(MSVC)
    target_compile_options(VirtualPiano PRIVATE /W4)
    target_compile_definitions(VirtualPiano PRIVATE _USE_MATH_DEFINES)
else()
    target_compile_options(VirtualPiano PRIVATE -Wall -Wextra -O2)
    if(APPLE)
        target_compile_definitions(VirtualPiano PRIVATE GL_SILENCE_DEPRECATION)
    endif()
endif()

# Print information
message(STATUS "RtAudio found: ${RTAUDIO_FOUND}")
message(STATUS "RtAudio include: ${RTAUDIO_INCLUDE_DIRS}")
message(STATUS "RtAudio libraries: ${RTAUDIO_LIBRARIES}")
message(STATUS "GLFW include: ${GLFW_INCLUDE_DIR}")
message(STATUS "GLFW library: ${GLFW_LIBRARY}")
