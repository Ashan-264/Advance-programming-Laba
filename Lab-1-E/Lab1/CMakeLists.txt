# Minimum CMake version required

cmake_minimum_required(VERSION 3.10)
project(ECE4122_6122_SFML)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Only add Lab1 subdirectory; SFML is used via find_package in Lab1
add_subdirectory(Lab1)

set(SFML_IGNORE_AUDIO_DEPENDENCIES TRUE)
