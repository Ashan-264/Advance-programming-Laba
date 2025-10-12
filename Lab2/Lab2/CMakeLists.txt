cmake_minimum_required(VERSION 3.20)
project(Lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable OpenMP
find_package(OpenMP REQUIRED)

# Workaround: Ignore missing SFML audio dependencies
set(SFML_IGNORE_AUDIO_DEPENDENCIES TRUE)

# --- Windows: use preinstalled SFML ---
if (WIN32)
    set(SFML_DIR "C:/SFML-2.6.1/lib/cmake/SFML")
    find_package(SFML 2.6 COMPONENTS system window graphics REQUIRED)
endif()

# --- Linux / PACE: build bundled SFML ---
if (UNIX)
    set(SFML_PATH "${CMAKE_SOURCE_DIR}/SFML")
    message(STATUS "Using bundled SFML from ${SFML_PATH}")
    add_subdirectory(${SFML_PATH} ${CMAKE_BINARY_DIR}/SFML-build)
endif()

# Collect all source files for Lab2
file(GLOB_RECURSE LAB2_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/code/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/code/*.h"
)

# Create the Lab2 executable
add_executable(Lab2 ${LAB2_SOURCES})

# Link against SFML and OpenMP
target_link_libraries(Lab2 PRIVATE sfml-system sfml-window sfml-graphics OpenMP::OpenMP_CXX)

# Include your code directory
target_include_directories(Lab2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/code)

# Windows-only: copy SFML DLLs after build
if (WIN32)
    add_custom_command(TARGET Lab2 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "C:/SFML-2.6.1/bin"
            "$<TARGET_FILE_DIR:Lab2>"
    )
endif()