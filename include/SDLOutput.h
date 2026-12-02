/*
 * Author: Sam D'Agostino
 * Assignment Title: SDL Output
 * Assignment Description: Generates the window and Displays the board using
 *  SDL plotter 
 * Due Date: 11/18/2026
 * Date Created: 11/18/2026
 * Date Last Modified: 11/18/2026
 */
#ifndef SDL_OUTPUT
#define SDL_OUTPUT

#include "WindowManager.h"
#include "GameObjects.h"
#include "OutputInterface.h"
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>

class SDLOutput : public OutputInterface {
    private:
        Player prevPlayer = NONE;
        WindowManager* wm;
        /*
         * description: Redraws one cell without affecting rest of board
         * return: void
         * precondition: A board and windowmanager exist, the cell is in bounds
         * postcondition: The cell is redrawn with the player colour
        */
        void drawCell(int row, int col, int p);
        /*
         * description: Uses plotter to draw a line from pos1 to pos2
         *              size is the line's thickness and color is its colour
         * return: void
         * precondition: Plotter is an active SDL_Plotter
         * postcondition: A new line is drawn on the plotter. 
         *                Doesn't update the screen.
        */
        void drawLine(point pos1, point pos2, color color, int size);

        /*
         * description:
         * return:
         * precondition:
         * postcondition:
         *
         */
        void drawBoard();

        /*
         * description: Uses plotter to draw a hexagon with centrepoint pos
         *              borderColor and fillColor determine the colours of the
         *              outline and area of the hexagon respectively
         *              Radius is the hexagon's radius
         * return: void
         * precondition: Plotter is an active SDL_Plotter
         * postcondition: Hexagon is drawn on plotter.
         *                Doesn't update the screen.
        */
        void drawHexagon(const point& pos, const color& borderColor,
                const color& fillColor, const int& radius);
        /*
         * description: Fills an existing hexagon's area with color
         *              pos is hexagon's centre
         *              radius is the hex's radius
         * return: void
         * precondition: Plotter is an active SDL_Plotter
         *               A hexagon with centre at pos of radius radius exists
         * postcondition: Existing hexagon is edited to be filled with color
        */
        void fillHexagon(color color, point pos, int radius);
        /*
         * description: Takes in a string and displays it on the screen with
         *              the specified parameters color, position of the first
         *              letter, and font size. Uses the drawLetter() function.
         * return: void
         * precondition: There is an existing plotter object
         * postcondition: The string is written onto the screen's memory
         *
         */
        void drawWord(color col, point startPos, int size, std::string word);
        /*
         * description:
         * return:
         * precondition:
         * postcondition:
         *
         */
        void drawLetter(const color& col, point pos, int size, char ch);
        /*
         * description: clears text with hardcoded coordinates with
         * background color.
         * return: void
         * precondition:
         * postcondition:
         *
         */
        void clearText();

        void makeBox(point pos, color col, color outlineColor, int l, int w, int outline);

    public:
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
        */
        SDLOutput (WindowManager* wm);
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
        */
        ~SDLOutput();
        void mainMenu();
        void outputPauseMenu();
        void outputHelpMenu();
        void outputMenuHeader();
        void outputHexBoard(const GameLogic& gl, const Move& lastMove);
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
        */
        void output(const GameLogic& gl, const Move& lastValidMove);
};

#endif
