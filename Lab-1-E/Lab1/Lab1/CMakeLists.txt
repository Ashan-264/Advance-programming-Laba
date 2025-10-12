cmake_minimum_required(VERSION 3.20)
project(Lab1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Workaround: Ignore missing SFML audio dependencies
set(SFML_IGNORE_AUDIO_DEPENDENCIES TRUE)

# --- Windows: use preinstalled SFML ---
if (WIN32)
    set(SFML_DIR "C:/SFML-2.6.1/lib/cmake/SFML")
    find_package(SFML 2.6 COMPONENTS system window graphics REQUIRED)
endif()

# --- Linux / PACE: build bundled SFML ---

# --- Linux / PACE: build bundled SFML ---
if (UNIX)
    set(SFML_PATH "${CMAKE_SOURCE_DIR}/SFML")
    message(STATUS "Using bundled SFML from ${SFML_PATH}")
    add_subdirectory(${SFML_PATH} ${CMAKE_BINARY_DIR}/SFML-build)
endif()

# Collect all source files for your lab
file(GLOB_RECURSE LAB1_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/code/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/code/*.h"
)

# Create the game executable
add_executable(BuzzyDefender ${LAB1_SOURCES})

# Link against SFML (works for both Windows + Linux cases)
target_link_libraries(BuzzyDefender PRIVATE sfml-system sfml-window sfml-graphics)

# Include your code directory
target_include_directories(BuzzyDefender PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/code)

# Windows-only: copy SFML DLLs after build
if (WIN32)
    add_custom_command(TARGET BuzzyDefender POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "C:/SFML-2.6.1/bin"
            "$<TARGET_FILE_DIR:BuzzyDefender>"
    )
endif()

# Always copy graphics folder (cross-platform)
add_custom_command(TARGET BuzzyDefender POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/graphics"
        "$<TARGET_FILE_DIR:BuzzyDefender>/graphics"
)
