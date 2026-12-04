/*
 * Author: Brennan Ellis
 * Assignment Title: Window Manager
 * Assignment Description: A wrapper around SDL_Plotter that
 *  controls the variables that are shared between
 *  SDL_Input and SDL_Output classes
 * Due Date: 11/16/2026
 * Date Created: 11/16/2026
 * Date Last Modified: 11/16/2026
 */
#include "WindowManager.h"
#include <string>

WindowManager::WindowManager() : 
    SDL_Plotter(HEIGHT, WIDTH, false),
    currentScene(HEX_BOARD)
{

    button seven(30, 30, "Test", point(WIDTH/2, HEIGHT/2), color(75, 207, 72), color(60, 140, 110), 5);
    mainMenuButtons = std::vector<button>{seven};
        setQuit(false);
}

void WindowManager::newSize(size_t boardSize) {
    CELL_RADIUS = BOARD_SIZE_SCALE * WIDTH * 3.0/(10 * boardSize);
    BOARD_SIZE = boardSize;
}

void WindowManager::changeScene(Scene s) {
    currentScene = s;
    
}

Scene WindowManager::getScene() const {
    return currentScene;
}


void WindowManager::clear() {
    for(size_t r = 0; r < HEIGHT; ++r) {
        for(size_t c = 0; c < WIDTH; ++c) {
            plotPixel(c,r,BACKGROUND_COLOR);
        }
    }
}

std::vector<button> WindowManager::getMainMenuButtons() const {
    return mainMenuButtons;
}

