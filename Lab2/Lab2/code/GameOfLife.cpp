/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Implements Conway's Game of Life using sequential, std::thread, and OpenMP modes.
Alive cells with 2–3 neighbors survive; dead cells with exactly 3 neighbors come to life.
*/

#include "GameOfLife.h"
#include <algorithm>
#include <omp.h>

GameOfLife::GameOfLife(int gridWidth, int gridHeight) 
    : width(gridWidth), height(gridHeight), rng(std::random_device{}()) {
    currentGrid.resize(height, std::vector<bool>(width, false));
    nextGrid.resize(height, std::vector<bool>(width, false));
}

void GameOfLife::randomizeGrid(double probability) {
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            currentGrid[y][x] = (dist(rng) < probability);
        }
    }
}

bool GameOfLife::isCellAlive(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height)
        return false;
    
    return currentGrid[y][x];
}

int GameOfLife::countLiveNeighbors(int x, int y) const {
    int count = 0;
    
    // Check all surrounding neighbors
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;  // skip center cell
                
            int nx = x + dx;
            int ny = y + dy;
            
            // make sure we don't go out of bounds
            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                if (currentGrid[ny][nx]) count++;
            }
        }
    }
    
    return count;
}

bool GameOfLife::applyRules(int x, int y) const {
    int neighbors = countLiveNeighbors(x, y);
    bool alive = currentGrid[y][x];
    
    // Game of Life rules
    if (alive) {
        return (neighbors == 2 || neighbors == 3);  // survival
    } else {
        return (neighbors == 3);  // new cells
    }
}

void GameOfLife::computeNextGenerationSequential() {
    //  go through every cell
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            nextGrid[y][x] = applyRules(x, y);
        }
    }
    
    // Swap  grids
    std::swap(currentGrid, nextGrid);
}

void GameOfLife::processRowRange(int startRow, int endRow) {
    for (int y = startRow; y < endRow; ++y) {
        for (int x = 0; x < width; ++x) {
            nextGrid[y][x] = applyRules(x, y);
        }
    }
}

void GameOfLife::computeNextGenerationThreaded(int numThreads) {
    std::vector<std::thread> threads;
    
    // Figure out how to split the work
    int rowsPerThread = height / numThreads;
    int leftover = height % numThreads;
    
    int start = 0;
    
    // Create threads
    for (int i = 0; i < numThreads; ++i) {
        int startRow = start;
        int endRow = start + rowsPerThread;
        
        // Give extra rows to first few threads
        if (i < leftover) {
            endRow++;
        }
        
        threads.emplace_back(&GameOfLife::processRowRange, this, startRow, endRow);
        start = endRow;
    }
    
    // Wait for all threads
    for (auto& t : threads) {
        t.join();
    }
    
    std::swap(currentGrid, nextGrid);
}

void GameOfLife::computeNextGenerationOpenMP(int numThreads) {
    omp_set_num_threads(numThreads);
    
    #pragma omp parallel for schedule(static)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            nextGrid[y][x] = applyRules(x, y);
        }
    }
    
    std::swap(currentGrid, nextGrid);
}