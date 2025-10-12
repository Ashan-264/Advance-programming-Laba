/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Header file for Conway's Game of Life implementation. Defines the GameOfLife
class with grid management, neighbor counting, rule application, and three
different processing methods (sequential, threaded, OpenMP).
*/

#pragma once

#include "GameParameters.h"
#include <vector>
#include <random>
#include <thread>
#include <chrono>

/**
 * GameOfLife class implements Conway's Game of Life cellular automaton
 * with support for sequential, threaded, and OpenMP processing
 */
class GameOfLife {
private:
    int width, height;
    std::vector<std::vector<bool>> currentGrid;
    std::vector<std::vector<bool>> nextGrid;
    std::mt19937 rng;
    
    /**
     * Counts live neighbors around a given cell
     * @param x x coordinate of cell
     * @param y y coordinate of cell  
     * @return number of live neighbors (0-8)
     */
    int countLiveNeighbors(int x, int y) const;
    
    /**
     * Applies Game of Life rules to determine next state
     * @param x x coordinate of cell
     * @param y y coordinate of cell
     * @return true if cell should be alive next generation
     */
    bool applyRules(int x, int y) const;
public:
    /**
     * Constructor for GameOfLife
     * @param gridWidth width of the game grid
     * @param gridHeight height of the game grid
     */
    GameOfLife(int gridWidth, int gridHeight);
    
    /**
     * Initializes grid with random alive/dead cells
     * @param probability chance of cell being alive (0.0-1.0)
     */
    void randomizeGrid(double probability = 0.3);
    
    /**
     * Checks if a cell is alive
     * @param x x coordinate
     * @param y y coordinate
     * @return true if cell is alive
     */
    bool isCellAlive(int x, int y) const;
    
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    
    /**
     * Computes next generation using sequential processing
     */
    void computeNextGenerationSequential();
    
    /**
     * Computes next generation using std::thread
     * @param numThreads number of threads to use
     */
    void computeNextGenerationThreaded(int numThreads);
    
    /**
     * Computes next generation using OpenMP
     * @param numThreads number of threads to use
     */
    void computeNextGenerationOpenMP(int numThreads);
    
private:
    /**
     * Helper function for threaded processing
     * @param startRow first row to process (inclusive)
     * @param endRow last row to process (exclusive)
     */
    void processRowRange(int startRow, int endRow);
};