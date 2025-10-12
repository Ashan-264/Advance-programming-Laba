/*
Author: Ashan Deen
Class: ECE4122
Last Date Modified: 10/10/2025

Description:
Implementation of SFML graphics renderer for Conway's Game of Life.
Renders live cells as white squares on black background with 60 FPS display
and handles window events for user interaction.
*/

#include "GameRenderer.h"
#include <iostream>

GameRenderer::GameRenderer(const GameParameters& params) 
    : cellSize(params.cellSize) {
    window.create(sf::VideoMode(params.windowWidth, params.windowHeight), 
                  "Game of Life - Lab2");
    window.setActive(true);
    window.setVisible(true);
    window.setKeyRepeatEnabled(false);
    window.setFramerateLimit(60);
}

bool GameRenderer::isOpen() const {
    return window.isOpen();
}

bool GameRenderer::handleEvents() {
    sf::Event event;
    bool continueRunning = true;

    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            continueRunning = false;
        }
        else if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
                continueRunning = false;
            }
        }
    }

    return continueRunning;
}

void GameRenderer::render(const GameOfLife& game) {
    window.clear(sf::Color::Black);
    
    // Draw new cells as white squares
    for (int y = 0; y < game.getHeight(); ++y) {
        for (int x = 0; x < game.getWidth(); ++x) {
            if (game.isCellAlive(x, y)) {
                float posX = static_cast<float>(x * cellSize);
                float posY = static_cast<float>(y * cellSize);
                
                sf::RectangleShape cell(sf::Vector2f(static_cast<float>(cellSize), static_cast<float>(cellSize)));
                cell.setPosition(posX, posY);
                cell.setFillColor(sf::Color::White);
                
                window.draw(cell);
            }
        }
    }
    
    window.display();
}