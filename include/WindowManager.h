/*
 * Author: Brennan Ellis
 * Assignment Title: Window Manager
 * Assignment Description: A wrapper around SDL_Plotter that
 *  controls the variables that are shared between
 *  SDL_Input and SDL_Output classes
 * Due Date: 12/04/2026
 * Date Created: 11/16/2026
 * Date Last Modified: 12/04/2026
 */

#ifndef WINDOW_MANAGER_H
#define WINDOW_MANAGER_H

#include "GameObjects.h"
#include "SDL_Plotter.h"
#include "uiButtons.h"

#define SQRT_3 1.73205080757
#define PI 3.1415926535

enum Scene : char {MAIN_MENU, HEX_BOARD, HELP_SCREEN,
    PAUSE_MENU, RESULTS_SCREEN};

class WindowManager : public SDL_Plotter {
    private:
        Scene currentScene;

    public:
        const size_t FPS = 30;
        const size_t MSPF = 1000/FPS;
        static const int WIDTH = 1200;
        static const int HEIGHT = 900;
        const color PLAYER1_COLOR{255, 0, 0};
        const color PLAYER2_COLOR{0,0,255};
        const color NOPLAYER_COLOR{180,180,180};
        const color BACKGROUND_COLOR{255,255,255};
        const color BORDER_COLOR{0,0,0};
        const color LAST_MOVE_BORDER_COLOR{255,255,255};
        const float BOARD_SIZE_SCALE = 0.9;
        const int BOARD_VERTICAL_SHIFT  = 0;
        int CELL_RADIUS;
        int BOARD_SIZE;
        std::vector<button> mainMenuButtons;
        std::vector<button> gameButtons;
        std::vector<button> pauseButtons;
        std::vector<button> resultsButtons;
        std::vector<button> helpButtons;

        static const int CENTERX = WIDTH/2;
        static const int CENTERY = HEIGHT/2;

        WindowManager();

        void newSize(size_t boardSize);

        void changeScene(Scene s);

        Scene getScene() const;

        void clear();

        std::vector<button> getMainMenuButtons() const;

};

#endif
