cmake_minimum_required(VERSION 3.22)
project(midi-utils VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(midi-utils STATIC
    src/MidiHandler.cpp
    src/MidiCCMapper.cpp
    src/MidiNoteProcessor.cpp
)

target_include_directories(midi-utils
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

option(MIDI_UTILS_BUILD_TESTS "Build midi-utils tests" OFF)
if(MIDI_UTILS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
