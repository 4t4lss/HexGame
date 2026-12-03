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

WindowManager::WindowManager() : 
    SDL_Plotter(HEIGHT, WIDTH, false),
    currentScene(HEX_BOARD)
{
        setQuit(false);
}

void WindowManager::newSize(size_t boardSize) {
    CELL_RADIUS = (int)(BOARD_SIZE_SCALE * WIDTH * 3/(10 * boardSize));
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
