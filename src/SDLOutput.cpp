/*
 * Author: Sam D'Agostino
 * Assignment Title: SDL Output
 * Assignment Description: Generates the window and Displays the board using
 *  SDL plotter 
 * Due Date: 11/18/2026
 * Date Created: 11/18/2026
 * Date Last Modified: 11/18/2026
 */
#include "SDLOutput.h"

struct pointPair {

    point p1, p2;
    pointPair(point p1, point p2) {
        this->p1 = p1;
        this->p2 = p2;
    }

};


struct charPlotter {
    char ch;
    std::vector<pointPair> points;

    charPlotter(const char ch) {
        this->ch = tolower(ch);
        switch (this->ch) {
            case 'a':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,0), point(1,0))
                };
                break;
            case 'b':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(0,-1), point(0,1)),
                    pointPair(point(0,0), point(1,0)),
                };
                break;
            case 'c':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                };
                break;
            case 'd':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(0,-1), point(0,1)),
                };
                break;
            case 'e':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,0), point(1,0)),
                };
                break;
            case 'f':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,0), point(1,0)),
                };
                break;
            case 'g':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(1,1), point(1,0)),
                    pointPair(point(0,0), point(1,0)),
                };
                break;
            case 'h':
                this->points = {
                    pointPair(point(-1,1), point(-1,-1)),
                    pointPair(point(1,1), point(1,-1)),
                    pointPair(point(-1,0), point(1,0)),
                };
                break;
            case 'i':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(0,1), point(0,-1)),
                    pointPair(point(-1,1), point(1,1)),
                };
                break;
            case 'j':
                this->points = {
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,1), point(-1,0)),
                };
                break;
            case 'k':
                this->points = {
                    pointPair(point(-1,1), point(-1,-1)),
                    pointPair(point(-1,0), point(0,0)),
                    pointPair(point(0,0), point(1,-1)),
                    pointPair(point(0,0), point(1,1)),
                };
                break;
            case 'l':
                this->points = {
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                };
                break;
            case 'm':
                this->points = {
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,-1), point(0,0)),
                    pointPair(point(0,0), point(1,-1)),
                    pointPair(point(1,-1), point(1,1)),
                };
                break;
            case 'n':
                this->points = {
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,-1), point(1,1)),
                    pointPair(point(1,-1), point(1,1)),
                };
                break;
            case 'o':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(1,-1), point(1,1)),
                };
                break;
            case 'p':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(1,-1), point(1,0)),
                    pointPair(point(-1,0), point(1,0))
                };
                break;
            case 'q':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(0,0), point(1,1)),
                };
                break;
            case 'r':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(1,-1), point(1,0)),
                    pointPair(point(-1,0), point(1,0)),
                    pointPair(point(0,0), point(1,1)),
                };
                break;
            case 's':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,0)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,0), point(1,0)),
                    pointPair(point(1,0), point(1,1)),
                };
                break;
            case 't':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(0,1), point(0,-1)),
                };
                break;
            case 'u':
                this->points = {
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,1), point(-1,-1)),
                };
                break;
            case 'v':
                this->points = {
                    pointPair(point(-1,-1), point(0,1)),
                    pointPair(point(1,-1), point(0,1)),
                };
                break;
            case 'w':
                this->points = {
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(0,0)),
                    pointPair(point(1,1), point(0,0)),
                    pointPair(point(1,-1), point(1,1)),
                };
                break;
            case 'x':
                this->points = {
                    pointPair(point(-1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,-1)),
                };
                break;
            case 'y':
                this->points = {
                    pointPair(point(-1,-1), point(0,0)),
                    pointPair(point(-1,1), point(1,-1)),
                };
                break;
            case 'z':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,1), point(1,-1)),
                    pointPair(point(-1,1), point(1,1)),
                };
                break;
            case ' ':
                this->points = {};
                break;
            case '0':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,-1)),
                };
                break;
            case '1':
                this->points = {
                    pointPair(point(0,-1), point(-1,0)),
                    pointPair(point(0,1), point(0,-1)),
                };
                break;
            case '2':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(1,-1), point(1,0)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,0), point(1,0)),
                    pointPair(point(-1,0), point(-1,1)),
                };
                break;
            case '3':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(0,0), point(1,0)),
                };
                break;
            case '4':
                this->points = {
                    pointPair(point(-1,0), point(-1,-1)),
                    pointPair(point(1,1), point(1,-1)),
                    pointPair(point(-1,0), point(1,0)),
                };
                break;
            case '5':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,0)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(-1,0), point(0,0)),
                    pointPair(point(0,0), point(1,1)),
                };
                break;
            case '6':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(-1,1), point(1,1)),
                    pointPair(point(1,1), point(1,0)),
                    pointPair(point(-1,0), point(1,0)),
                };
                break;

            case '7':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,1), point(1,-1)),
                };
                break;
            case '8':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,0), point(1,0)),
                    pointPair(point(-1,1), point(1,1))
                };
                break;
            case '9':
                this->points = {
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(-1,-1), point(-1,0)),
                    pointPair(point(1,-1), point(1,1)),
                    pointPair(point(-1,0), point(1,0))
                };
                break;
            case '=':
                this->points = {
                    pointPair(point(-1,0), point(1,0)),
                    pointPair(point(-1,1), point(1,1))
                };
                break;
            case '!':
                this->points = {
                    pointPair(point(0,-1), point(0,0)),
                    pointPair(point(0,1), point(0,1))
                };
                break;
            case '.':
                this->points = {
                    pointPair(point(0,1), point(0,1))
                };
                break;
            case ':':
                this->points = {
                    pointPair(point(0,1), point(0,1)),
                    pointPair(point(0,-1), point(0,-1))
                };
                break;
            default:
                this->points = {pointPair(point(-1,1), point(1,1))};
                break;
        }
    }
};


bool operator==(const color& lhs, const color& rhs) {
    return lhs.R == rhs.R &&
        lhs.G == rhs.G &&
        lhs.B == rhs.B; 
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
        point pos1(pos.x + (chP.points[i].p1.x * size), pos.y + (chP.points[i].p1.y * size));
        point pos2(pos.x + (chP.points[i].p2.x * size), pos.y + (chP.points[i].p2.y * size));
        drawLine(pos1, pos2, col, 3);
    }

}


void SDLOutput::drawWord(color col, point startPos, int size, std::string word) {
    const int spacing = 8;
    for (size_t i = 0; word[i] != '\0'; ++i) {
        point currPos(startPos.x + ((2 * size) + spacing) * i, startPos.y);
        for (size_t y = currPos.y-size-3; y < currPos.y+size+3; ++y) {
            for (size_t x = currPos.x-size-3; x < currPos.x+size+3; ++x) {
                wm->plotPixel(x, y, wm->BACKGROUND_COLOR);
            }
        }
        drawLetter(col, currPos, size, word[i]);
    }

}

void SDLOutput::drawHexagon(const point& pos, const color& borderColor,
        const color& fillColor, const int& radius) {
    for(int i = 0; i < 6; i++) {
        point pos1(pos.x + cos(i * PI / 3) * radius,
                pos.y + sin(i * PI / 3) * radius);
        point pos2(pos.x + cos((i+1) * PI / 3) * radius,
                pos.y + sin((i+1) * PI / 3) * radius);
        drawLine(pos1, pos2, borderColor, 2);
    }
    fillHexagon(fillColor, pos, radius);

}

void SDLOutput::fillHexagon(color fillColor, point pos, int radius) {
    for (int y = -radius; y < radius; ++y) {
        for (int x = -radius; x < radius; ++x) {
            if (abs(y) <= -1 * sqrt(3) * (abs(x) - radius) &&
                    abs(y) <= radius * sqrt(3) / 2) {
                size_t colorCheck = wm->getColor(x + pos.x, y + pos.y);
                if (colorCheck != 0) {
                    wm->plotPixel(x + pos.x, y + pos.y, fillColor);
                }
            }
        }
    }
}

void SDLOutput::drawCell(int row, int col, int p) {
        int posX = -round(3.0 * wm->CELL_RADIUS* (col - row) / 2); 
        int posY = -round((SQRT_3 * wm->CELL_RADIUS) *
                (wm->BOARD_SIZE - 1.0 - row - col) / 2);
        point pos(posX + wm->CENTERX, posY + wm->CENTERY);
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

        drawHexagon(pos, wm->BORDER_COLOR, cellCol, wm->CELL_RADIUS);  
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
    //IMPLEMENT ME
}

SDLOutput::~SDLOutput(){
    //IMPLEMENT ME
}

void SDLOutput::mainMenu() {
    outputMenuHeader();
}

void SDLOutput::outputPauseMenu() {
    outputMenuHeader();
}

void SDLOutput::outputHelpMenu() {
    outputMenuHeader();
}

void SDLOutput::outputMenuHeader(){
    drawWord(wm->PLAYER1_COLOR, point(500,60), 30, "HEX");
    drawWord(wm->NOPLAYER_COLOR, point(400,130), 10, "Made by GCC");
    drawHexagon(point(80,80), wm->PLAYER1_COLOR, wm->PLAYER1_COLOR, 60);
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
        
        prevPlayer = gl.getCurrentPlayer();

        if (gl.getWinner() == 1) {
            plrWord = "Player 1 WINS!";
            currCol = wm->PLAYER1_COLOR;
        }
        else if (gl.getWinner() == 2) {
            plrWord = "Player 2 WINS!";
            currCol = wm->PLAYER2_COLOR;
        }
        drawWord(currCol, point(30,30), 10, plrWord);
        drawCell(lastMove.c.row,lastMove.c.col,lastMove.p);
    }

    drawWord(wm->NOPLAYER_COLOR, point(700,30), 10, timerSS.str());
    
    wm->update();
    wm->Sleep(wm->MSPF);

}

void SDLOutput::outputHexBoard(const GameLogic& gl) {

        int radius = wm->CELL_RADIUS;
        int size = gl.getBoardSize();
        
        const int lineThick = 25;
        const int thick2 = lineThick / 2;

        int sideCalc = radius * (3 * size - 1) / 4;
        int upCalc = sqrt(3)*size*radius/4;
        point left(wm->WIDTH*0.5 - sideCalc, wm->HEIGHT/2); 
        point right(wm->WIDTH*0.5 + sideCalc, wm->HEIGHT/2); 
        point up(wm->WIDTH*0.5, wm->HEIGHT/2 + upCalc); 
        point down(wm->WIDTH*0.5, wm->HEIGHT/2 - upCalc); 

        drawLine(point(left.x, left.y + thick2), point(up.x-thick2,up.y), wm->PLAYER1_COLOR, lineThick);
        drawLine(point(up.x+thick2,up.y), point(right.x, right.y+thick2), wm->PLAYER2_COLOR, lineThick);
        drawLine(point(right.x,right.y-thick2), point(down.x+thick2,down.y), wm->PLAYER1_COLOR, lineThick);
        drawLine(point(down.x-thick2, down.y), point(left.x,left.y-thick2), wm->PLAYER2_COLOR, lineThick);
        for (int c = 0; c < size; ++c) {
            for (int r = 0; r < size; ++r) {
                int p = gl.getCellOwner(r,c);
                drawCell(r,c,p);
            }
        }
}
