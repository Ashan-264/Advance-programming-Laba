# Minimum CMake version required

cmake_minimum_required(VERSION 3.10)
project(ECE4122_6122_SFML)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add Lab1 and Lab2 subdirectories
add_subdirectory(Lab2)

set(SFML_IGNORE_AUDIO_DEPENDENCIES TRUE)
