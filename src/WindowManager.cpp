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
    //Main menu buttons
    button seven(7, 400, 90, "7x7", point(600, 420),
            color(102, 255, 102), color(0, 204, 0), 5);
    button nine(9, 400, 90, "9x9", point(600, 560),
            color(255, 255, 102), color(204, 204, 0), 5);
    button eleven(11, 400, 90, "11x11", point(600, 700),
            color(255,102,102), color(204, 0, 0), 5);
    button quit(QUIT, 290, 100, "Quit", point(195, 825),
            color(102, 102, 102), color(0, 0, 0), 5);
    button help(HELP, 90, 90, "?", point(1105, 822),
    color(153, 153, 153), color(0, 0, 0), 5);
    mainMenuButtons = std::vector<button>{seven, nine, eleven, quit};

    //Buttons displaying during gameplay
    button gHelp(HELP, 90, 90, "?", point(1000, 65),
    color(153, 153, 153), color(0, 0, 0), 5);
    button pause(PAUSE, 90, 90, "#", point(1115, 65),
    color(153, 153, 153), color(0, 0, 0), 5);
    gameButtons = std::vector<button> {gHelp, pause};

    //Buttons displayed on the Pause and Win screen
    button resume(PAUSE, 400, 90, "Resume", point(600, 430), color(153, 153, 153), color(0, 0, 0), 5);
    button restart(RESTART, 400, 90, "Restart", point(600, 430), color(153, 153, 153), color(0, 0, 0), 5);
    button mainMenu(GO_TO_MAIN_MENU, 400, 90, "Main Menu", point(600, 585), color(153, 153, 153), color(0, 0, 0), 5);
    button prQuit(QUIT, 400, 90, "Quit", point(600, 740), color(153, 153, 153), color(0, 0, 0), 5);
    pauseButtons = std::vector<button> {resume, mainMenu, prQuit};
    resultsButtons = std::vector<button> {restart, mainMenu, prQuit};

    //Buttons displayed on the help screen
    button returnToGame(PAUSE, 90, 90, "?", point(1120, 830),
    color(153, 153, 153), color(0, 0, 0), 5);    
    helpButtons = std::vector<button> {returnToGame};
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

