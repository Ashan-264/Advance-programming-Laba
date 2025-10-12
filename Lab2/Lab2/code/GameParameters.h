/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Header file defining command line parameters and processing types for
Conway's Game of Life. Contains GameParameters struct and parsing functions.
*/

#pragma once
#include <string>

/**
 * Enumeration for different processing types
 */
enum class ProcessingType {
    SEQ,    // Sequential processing
    THRD,   // std::thread processing  
    OMP     // OpenMP processing
};

/**
 * Structure to hold all command line parameters
 */
struct GameParameters {
    int numThreads = 8;           // Number of threads (default: 8)
    int cellSize = 5;             // Cell size in pixels (default: 5)
    int windowWidth = 800;        // Window width (default: 800)
    int windowHeight = 600;       // Window height (default: 600)
    ProcessingType procType = ProcessingType::THRD;  // Processing type
    
    int getGridWidth() const { return windowWidth / cellSize; }
    int getGridHeight() const { return windowHeight / cellSize; }
};

/**
 * Parses command line arguments
 * @param argc argument count
 * @param argv argument values
 * @param params reference to GameParameters to fill
 * @return true if parsing successful
 */
bool parseArgs(int argc, char* argv[], GameParameters& params);

/**
 * Converts ProcessingType to string
 * @param type ProcessingType to convert
 * @return string representation
 */
std::string processingTypeToString(ProcessingType type);