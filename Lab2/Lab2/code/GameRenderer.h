/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Header file for SFML graphics renderer for Conway's Game of Life.
Handles window creation, rendering live cells as white squares,
and input event handling for exit conditions.
*/

#pragma once

#include "GameOfLife.h"
#include "GameParameters.h"
#include <SFML/Graphics.hpp>

/**
 * GameRenderer class handles SFML graphics display
 */
class GameRenderer {
private:
    sf::RenderWindow window;    // SFML render window
    int cellSize;               // Size of each cell in pixels
    
public:
    /**
     * Constructor for GameRenderer
     * @param params GameParameters containing window size and cell size
     */
    GameRenderer(const GameParameters& params);
    
    /**
     * Checks if window is still open
     * @return true if window is open
     */
    bool isOpen() const;
    
    /**
     * Handles window events (close button, escape key)
     * @return true if should continue running, false to exit
     */
    bool handleEvents();
    
    /**
     * Renders current state of the game
     * @param game GameOfLife instance to render
     */
    void render(const GameOfLife& game);
    
    sf::RenderWindow& getWindow() { return window; }
};