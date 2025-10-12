/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Implements command line argument parsing for Conway's Game of Life.
Handles parsing of -n, -c, -x, -y, -t flags with validation and default values.
*/

#include "GameParameters.h"
#include <iostream>
#include <string>
#include <cstring>

bool parseArgs(int argc, char* argv[], GameParameters& params) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            params.numThreads = std::atoi(argv[i + 1]);
            if (params.numThreads < 2) {
                std::cerr << "Error: Need at least 2 threads\n";
                return false;
            }
            i++;
        }
        else if (strcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            params.cellSize = std::atoi(argv[i + 1]);
            if (params.cellSize < 1) {
                std::cerr << "Error: Cell size must be greater than or equal to 1\n";
                return false;
            }
            i++;
        }
        else if (strcmp(argv[i], "-x") == 0 && i + 1 < argc) {
            params.windowWidth = std::atoi(argv[i + 1]);
            if (params.windowWidth <= 0) {
                std::cerr << "Error: Window width must be greater than 0\n";
                return false;
            }
            i++;
        }
        else if (strcmp(argv[i], "-y") == 0 && i + 1 < argc) {
            params.windowHeight = std::atoi(argv[i + 1]);
            if (params.windowHeight <= 0) {
                std::cerr << "Error: Window height must be > 0\n";
                return false;
            }
            i++;
        }
        else if (strcmp(argv[i], "-t") == 0 && i + 1 < argc) {
            std::string typeStr = argv[i + 1];
            if (typeStr == "SEQ") {
                params.procType = ProcessingType::SEQ;
            }
            else if (typeStr == "THRD") {
                params.procType = ProcessingType::THRD;
            }
            else if (typeStr == "OMP") {
                params.procType = ProcessingType::OMP;
            }
            else {
                std::cerr << "Error: Type must be SEQ, THRD, or OMP\n";
                return false;
            }
            i++;
        }
        else {
            std::cerr << "Unknown argument: " << argv[i] << "\n";
            std::cerr << "Usage: " << argv[0] << " [-n threads] [-c cellsize] [-x width] [-y height] [-t type]\n";
            std::cerr << "Valid types: SEQ, THRD, OMP\n";
            return false;
        }
    }
    
    return true;
}

std::string processingTypeToString(ProcessingType type) {
    switch (type) {
        case ProcessingType::SEQ: return "single thread";
        case ProcessingType::THRD: return "std::threads";
        case ProcessingType::OMP: return "OMP threads";
        default: return "unknown";
    }
}