/*
 * Author: Sam D'Agostino, Dominic Bassi
 * Assignment Title: SDL Output
 * Assignment Description: Implements SDLOutput.h
 * Due Date: 12/04/2026
 * Date Created: 10/23/2026
 * Date Last Modified: 12/04/2026
 */
#include "SDLOutput.h"
#include <iostream>


bool operator==(const color& lhs, const color& rhs) {
    return lhs.R == rhs.R &&
        lhs.G == rhs.G &&
        lhs.B == rhs.B; 
}

bool operator!=(const size_t& lhs, const color& rhs) {
    return lhs!=
        static_cast<Uint32>(RED_SHIFT * rhs.R +
                GREEN_SHIFT * rhs.G +
                BLUE_SHIFT * rhs.B);
}

void SDLOutput::clearText() {
    for (size_t y = 10; y < 50; ++y) {
        for (size_t x = 10; x < 270; ++x) {
            wm->plotPixel(x, y, wm->BACKGROUND_COLOR);
        }
    }
}


void SDLOutput::drawLine(point pos1, point pos2, color lineColor, int size) {
    int dx = abs(pos2.x - pos1.x);
    int dy = abs(pos2.y - pos1.y);
    int sx, sy;
    int err = dx - dy;
    int sizeOffset = size/2;

    if (pos1.x < pos2.x) {
        sx = 1;
    }
    else {
        sx = -1;
    }

    if (pos1.y < pos2.y) {
        sy = 1;
    }
    else {
        sy = -1;
    }

    while (pos1.x != pos2.x + sx || pos1.y != pos2.y + sy) {

        for (int sizeY = -sizeOffset; sizeY <= sizeOffset; ++sizeY) {
            for (int sizeX = -sizeOffset; sizeX <= sizeOffset; ++sizeX) {
                wm->plotPixel(pos1.x + sizeX, pos1.y + sizeY, lineColor);
            }
        }
        if (pos1.x == pos2.x && pos1.y == pos2.y) {
            pos1.x += sx;
            pos1.y += sy;
        }
        else {
            int e2 = 2 * err;
            if (e2 > -dy) {
                err -= dy;
                pos1.x += sx;
            }
            if (e2 < dx) {
                err += dx;
                pos1.y += sy;
            }
        }
    };

}



void SDLOutput::drawLetter(const color& col, point pos, int size, char ch) {

    charPlotter chP(ch);
    for (size_t i = 0; i < chP.points.size(); ++i) {
        point pos1(pos.x + (chP.points[i].p1.x * size),
                pos.y + (chP.points[i].p1.y * size));
        point pos2(pos.x + (chP.points[i].p2.x * size),
                pos.y + (chP.points[i].p2.y * size));
        drawLine(pos1, pos2, col, 3);
    }

}


void SDLOutput::drawWord(color col, point startPos, int size, std::string word,bool centered, bool clearBehind) {
    const int spacing = 8;
    if(centered) {
        startPos.x = startPos.x - (word.length()-1)*(size+spacing/2);
    }
    for (size_t i = 0; word[i] != '\0'; ++i) {
        point currPos(startPos.x + ((2 * size) + spacing) * i, startPos.y);
        if (clearBehind) {
            for (size_t y = currPos.y-size-3; y < currPos.y+size+3; ++y) {
                for (size_t x = currPos.x-size-3; x < currPos.x+size+3; ++x) {
                    wm->plotPixel(x, y, wm->BACKGROUND_COLOR);
                }
            }
        }
        drawLetter(col, currPos, size, word[i]);
    }

}

void SDLOutput::drawHexagon(const point& pos, const color& borderColor,
        const color& fillColor, const int& radius) {
    fillHexagon(fillColor, pos, radius);
    for(int i = 0; i < 6; i++) {
        point pos1(pos.x + cos(i * PI / 3) * radius,
                pos.y + sin(i * PI / 3) * radius);
        point pos2(pos.x + cos((i+1) * PI / 3) * radius,
                pos.y + sin((i+1) * PI / 3) * radius);
        drawLine(pos1, pos2, borderColor, 2);
    }

}

void SDLOutput::fillHexagon(color fillColor, point pos, int radius) {
    for (int y = -radius; y < radius; ++y) {
        for (int x = -radius; x < radius; ++x) {
            if (abs(y) <= -1 * sqrt(3) * (abs(x) - radius) &&
                    abs(y) <= radius * sqrt(3) / 2) {
                size_t colorCheck = wm->getColor(x + pos.x, y + pos.y);
                if (colorCheck != wm->BORDER_COLOR) {
                    wm->plotPixel(x + pos.x, y + pos.y, fillColor);
                }
            }
        }
    }
}

void SDLOutput::drawCell(int row, int col, int p, color borderColor) {
    int posX = (3 * row + 3 * col) * wm->CELL_RADIUS / 2 //Matrix Transformation
        + wm->CENTERX - 3*wm->CELL_RADIUS*(wm->BOARD_SIZE-1)/2;  //Center on Screen
    int posY = SQRT_3 * (row - col) * wm->CELL_RADIUS / 2 //Matrix Transformation
        + wm->CENTERY; //Center
    point pos(posX, posY);
    color cellCol;
    if (p == 0) {
        cellCol = wm->NOPLAYER_COLOR; //neutral 
    }
    else if (p == 1) {
        cellCol = wm->PLAYER1_COLOR;
    }
    else {
        cellCol = wm->PLAYER2_COLOR;
    }

    drawHexagon(pos, borderColor, cellCol, wm->CELL_RADIUS);  
}


void SDLOutput::makeBox(point pos, color col, color outlineColor, int l, int w, int outline) {
    for (int yVals = -w/2; yVals < w/2; ++yVals) {
        for (int xVals = -l/2; xVals < l/2; ++xVals) {
            if ((pos.x + xVals <= wm->WIDTH) && (pos.y + yVals <= wm->HEIGHT)) {
                wm->plotPixel(pos.x + xVals, pos.y + yVals, col);
            }
        }
    }

    if (outline > 0) {
        drawLine(point(pos.x-(l/2), pos.y-(w/2)), 
                point(pos.x + (l/2), pos.y-(w/2)), outlineColor, outline);
        drawLine(point(pos.x-(l/2), pos.y+(w/2)), 
                point(pos.x - (l/2), pos.y-(w/2)), outlineColor, outline);
        drawLine(point(pos.x+(l/2), pos.y-(w/2)), 
                point(pos.x + (l/2), pos.y+(w/2)), outlineColor, outline);
        drawLine(point(pos.x-(l/2), pos.y+(w/2)), 
                point(pos.x + (l/2), pos.y+(w/2)), outlineColor, outline);
    }

}

SDLOutput::SDLOutput (WindowManager* wm) : wm{wm}{
}

SDLOutput::~SDLOutput(){}

void SDLOutput::outputMenu(Player winner){
    if (wm->getScene() != lastScene){
        wm->clear();
        // Display the win screen
        if (wm->getScene() == RESULTS_SCREEN) {
            color winColor = (winner == PLAYER1) ? wm->PLAYER1_COLOR : wm->PLAYER2_COLOR;
            std::string winTitle = (winner == PLAYER1) ? "Player 1" : "Player 2";
            drawWord(winColor, point(wm->CENTERX, 135), 40, winTitle, true);
            drawWord(winColor, point(wm->CENTERX, 285), 40, "Wins!", true);
        }
        else if (wm->getScene() != HEX_BOARD) {
            // Output the menu header
            const int r = 75;
            drawWord(wm->PLAYER1_COLOR, point(496, 160), 48, "HEX");
            drawWord(wm->NOPLAYER_COLOR, point(380, 270), 18, "Made by GCC");
            drawHexagon(point(115, 150), wm->PLAYER1_COLOR, wm->PLAYER1_COLOR, r);
            drawHexagon(point(245, 255), wm->PLAYER1_COLOR, wm->PLAYER1_COLOR, r);
            drawHexagon(point(955, 255), wm->PLAYER2_COLOR, wm->PLAYER2_COLOR, r);
            drawHexagon(point(1085, 150), wm->PLAYER2_COLOR, wm->PLAYER2_COLOR, r);

            // Write the help text if the scene is the help screen
            if (wm->getScene() == HELP_SCREEN) {
                drawWord(color(0, 0, 0), point(wm->CENTERX, 450), 10, "How to play: Click to place tiles.", true);
                drawWord(color(0, 0, 0), point(wm->CENTERX, 520), 10, "Take turns placing tiles anywhere", true);
                drawWord(color(0, 0, 0), point(wm->CENTERX, 590), 10, " on the board. To win, connect your", true);
                drawWord(color(0, 0, 0), point(wm->CENTERX, 660), 10, "two ends of the board with your", true);
                drawWord(color(0, 0, 0), point(wm->CENTERX, 730), 10, "tiles.", true);
            }
        }

        // Output the buttons
        outputMenuButtons();
        lastScene = wm->getScene();
    }
    
    wm->update();
    wm->Sleep(wm->MSPF);
}

void SDLOutput::outputMenuButtons(){
    const std::vector<button> *buttons = &wm->gameButtons;
    switch (wm->getScene()) {
        case MAIN_MENU:
            buttons = &wm->mainMenuButtons;
            break;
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
    }

    for (button currB : *buttons) {
        // std::cout << currB.getText() << '\n';
        makeBox(currB.getPosition(), currB.getBodyColor(), currB.getBorderColor(),
                currB.getLength(), currB.getWidth(), currB.getBorderThickness());
        if (currB.getText().length() > 0) {
            int wordSize = currB.getWidth() * 0.2;
            // 8 is the word spacing below
            int wordSizeLength = (currB.getText().length() - 1) * (wordSize + 8 / 2) * 2;
            if (wordSizeLength > (currB.getLength() * 0.95)) {
                int newWordSize = ((currB.getLength()) / (currB.getText().length() - 1)) - 8;
                wordSize = newWordSize;
            }

            drawWord(currB.getBorderColor(), currB.getPosition(), wordSize, currB.getText(), true, false);
        }
    }
}



void SDLOutput::output(const GameLogic& gl, const Move& lastMove){
    std::stringstream timerSS;
    timerSS << "Timer: ";
    timerSS << std::setw(2) << gl.getTimer()/1000;
    timerSS << "." << std::setw(1) << (gl.getTimer()+50)%1000/100;
    color currCol;
    std::string plrWord;
    
    if(gl.getCurrentPlayer() != prevPlayer) {
        if (gl.getCurrentPlayer() == 1) {
            currCol = wm->PLAYER1_COLOR;
            plrWord = "Player: 1";
        }
        else if (gl.getCurrentPlayer() == 2) {
            currCol = wm->PLAYER2_COLOR;
            plrWord = "Player: 2";
        }
        else {
            currCol = wm->NOPLAYER_COLOR;
        }
        prevPlayer = gl.getCurrentPlayer();
        drawWord(currCol, point(30,30), 10, plrWord);
    }
    if(lastMove.valid) {
        if (gl.getWinner() == 1) {
            plrWord = "Player 1 WINS!";
        }
        else if (gl.getWinner() == 2) {
            plrWord = "Player 2 WINS!";
        }
        Move previous = gl.getPreviousValidMove();
        drawWord(currCol, point(30,30), 10, plrWord);
        drawWord(wm->NOPLAYER_COLOR, point(30,wm->HEIGHT-30), 10, std::string(ERR_MSG_LENGTH, ' '));
        drawCell(previous.c.row,previous.c.col,previous.p,wm->BORDER_COLOR);
        drawCell(lastMove.c.row,lastMove.c.col,lastMove.p,wm->LAST_MOVE_BORDER_COLOR);

        if(gl.getWinner() != 0) {
            currCol = wm->PLAYER2_COLOR;
            wm->changeScene(RESULTS_SCREEN);
            wm->update();
            wm->Sleep(1500);
        }
    }

    std::string errmsg = lastMove.result;
    if(errmsg != "ACCEPTED") {
        errmsg = errmsg + std::string(ERR_MSG_LENGTH-errmsg.size(), ' ');
        drawWord(wm->NOPLAYER_COLOR, point(30,wm->HEIGHT-30), 10, errmsg);
    }

    drawWord(wm->NOPLAYER_COLOR, point(630,30), 10, timerSS.str());

    wm->update();
    wm->Sleep(wm->MSPF);

}

void SDLOutput::outputHexBoard(const GameLogic& gl) {

    wm->clear();
    
    outputMenuButtons();
    lastScene = HEX_BOARD;

    int radius = wm->CELL_RADIUS;
    int size = gl.getBoardSize();

    const int lineThick = 25;
    const int thick2 = lineThick / 2;

    int sideCalc = radius * (3 * (size * 2) - 1) / 4;
    int upCalc = sqrt(3)*(size*2)*radius/4;
    point left(wm->WIDTH*0.5 - sideCalc, wm->HEIGHT/2); 
    point right(wm->WIDTH*0.5 + sideCalc, wm->HEIGHT/2); 
    point up(wm->WIDTH*0.5, wm->HEIGHT/2 + upCalc); 
    point down(wm->WIDTH*0.5, wm->HEIGHT/2 - upCalc); 

    drawLine(point(left.x, left.y + thick2), point(up.x-thick2,up.y), wm->PLAYER2_COLOR, lineThick);
    drawLine(point(up.x+thick2,up.y), point(right.x, right.y+thick2), wm->PLAYER1_COLOR, lineThick);
    drawLine(point(right.x,right.y-thick2), point(down.x+thick2,down.y), wm->PLAYER2_COLOR, lineThick);
    drawLine(point(down.x-thick2, down.y), point(left.x,left.y-thick2), wm->PLAYER1_COLOR, lineThick);

    for (int c = 0; c < size; ++c) {
        for (int r = 0; r < size; ++r) {
            int p = gl.getCellOwner(r,c);
            drawCell(r,c,p,wm->BORDER_COLOR);
        }
    }
}
