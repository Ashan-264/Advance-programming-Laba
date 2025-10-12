/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Main application file for Conway's Game of Life. Handles command line parsing,
creates the game grid and renderer, runs the main game loop with timing
measurements, and displays results using SFML graphics.
*/

#include "GameOfLife.h"
#include "GameRenderer.h"
#include "GameParameters.h"
#include <iostream>
#include <chrono>

int main(int argc, char* argv[])
{
    // Parse command line arguments
    GameParameters params;
    if (!parseArgs(argc, argv, params))
    {
        return -1;
    }
    
    // Create game instance and renderer
    GameOfLife game(params.getGridWidth(), params.getGridHeight());
    GameRenderer renderer(params);

    // Initialize game state with random pattern
    game.randomizeGrid(0.3);  // 30% probability of alive cells
    
    // Main game loop
    
    while (true)
    {
        if (!renderer.isOpen()) break;
        if (!renderer.handleEvents()) break;

        // Time only the computation phase (exclude rendering)
        auto startTime = std::chrono::high_resolution_clock::now();

        // Compute next generation based on processing type
        switch (params.procType)
        {
            case ProcessingType::SEQ:
                game.computeNextGenerationSequential();
                break;
            case ProcessingType::THRD:
                game.computeNextGenerationThreaded(params.numThreads);
                break;
            case ProcessingType::OMP:
                game.computeNextGenerationOpenMP(params.numThreads);
                break;
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);

        // get timing for 100 generations
        static long long totalTime = 0;
        static int count = 0;

        totalTime += duration.count();
        count++;

        // Output timing every 100 generations as required
        if (count >= 100)
        {
            std::cout << "100 generations took " << totalTime << " microseconds with ";
            switch (params.procType)
            {
                case ProcessingType::SEQ:  
                    std::cout << "single thread"; 
                    break;
                case ProcessingType::THRD: 
                    std::cout << params.numThreads << " std::threads"; 
                    break;
                case ProcessingType::OMP:  
                    std::cout << params.numThreads << " OMP threads"; 
                    break;
            }
            std::cout << ".\n";

            // Reset counters for next set of generations
            count = 0;
            totalTime = 0;
        }

        // Render current game state
        renderer.render(game);
    }

    return 0;
}