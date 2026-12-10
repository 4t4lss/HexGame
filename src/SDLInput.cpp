/*
 * Author: Sam D'Agostino, Andres Cardenas, Shawn Douglas
 * Assignment Title: SDL Input
 * Assignment Description: Implements SDLOutput.h
 * Due Date: 12/04/2026
 * Date Created: 11/16/2026
 * Date Last Modified: 12/4/2026
 */

#include "SDLInput.h"
#include <iostream>

SDLInput::SDLInput (WindowManager* wm) : wm(wm) {
}

SDLInput::~SDLInput() {
}

bool SDLInput::getMove(Move& move) {
    bool moveExists = lastClick.x != -1;

    if(moveExists){
        float tx,ty; //Transformed cordinates
        int row, col;

        // store board size for coordinate conversion
        point click = lastClick;

        //std::cout << "(" << click.x << "," << click.y << ")->";

        click.x = click.x - wm->CENTERX +
            wm->CELL_RADIUS*3*(wm->BOARD_SIZE-1)/2; //Undo centering
        click.y = click.y - wm->CENTERY; //Undo centering

        //std::cout << "(" << click.x << "," << click.y << ")->";

        //Inverse Matrix Tranformations
        tx = (click.x + SQRT_3 * click.y) / (3.0 * wm->CELL_RADIUS);
        ty = (click.x - SQRT_3 * click.y) / (3.0 * wm->CELL_RADIUS);

        row = static_cast<int>(tx+0.5);
        col = static_cast<int>(ty+0.5);

        //Checking Corners
        float ct = 2*(tx-row) + (ty-col);
        float cb = (tx-row) + 2*(ty-col);

        if(fabs(ct) > 1 || fabs(cb) > 1) {
            if(ct<0) {
                if(ct<cb) row = row-1;
                else col = col - 1;
            }
            else {
                if(ct<cb) col = col+1;
                else row = row+1;
            }
        }

        lastClick.x = -1;
        lastClick.y = -1;

        //std::cout << "(" << row << "," << col << ")" << std::endl;

        move.c.col = col;
        move.c.row = row;
    }
    move.valid = moveExists;

    return moveExists;
}

size_t SDLInput::getInstruction() {
    bool clickExists = wm->mouseClick();
    size_t returnCode = 0;

    if(clickExists){
        std::vector<button>* buttons;
        switch (wm->getScene()) {
            case PAUSE_MENU:
                buttons = &wm->pauseButtons;
                break;
            case RESULTS_SCREEN:
                buttons = &wm->resultsButtons;
                break;
            case HELP_SCREEN:
                buttons = &wm->helpButtons;
                break;
            case HEX_BOARD:
                buttons = &wm->gameButtons;
                break;
            case MAIN_MENU:
                buttons = &wm->mainMenuButtons;
                break;
            default:
                break;

        }
        point click = wm->getMouseClick();
        for(button b : *buttons) {
            if(b.clickInside(click)) {
                returnCode = b.getReturnCode();
            }
        }

        if(returnCode == 0) {
            lastClick = click;
        }
        else {
            lastClick.x = -1;
            lastClick.y = -1;
        }
    }
    return returnCode;
}

size_t SDLInput::getBoardSize() {
    return getInstruction();
}

bool SDLInput::isRunning() {
    return !wm->getQuit();
}
