/*
 * Author: Sam D'Agostino, Dominic Bassi
 * Assignment Title: SDL Output
 * Assignment Description: Generates the window and Displays the board using
 *  SDL plotter 
 * Due Date: 12/04/2026
 * Date Created: 11/16/2026
 * Date Last Modified: 12/04/2026
 */
#ifndef SDL_OUTPUT
#define SDL_OUTPUT

#include "WindowManager.h"
#include "GameObjects.h"
#include "OutputInterface.h"
#include "charPlotter.h"
#include <cmath>
#include <string>
#include <sstream>
#include <iomanip>

class SDLOutput : public OutputInterface {
    private:
        Player prevPlayer = NONE;
        const size_t ERR_MSG_LENGTH = 20;
        WindowManager* wm;
        /*
         * description: Redraws one cell without affecting rest of board
         * return: void
         * precondition: A board and windowmanager exist, the cell is in bounds
         * postcondition: The cell is redrawn with the player colour
         */
        void drawCell(int row, int col, int p, color borderColor);
        /*
         * description: Uses plotter to draw a line from pos1 to pos2
         *              size is the line's thickness and color is its colour
         * return: void
         * precondition: Plotter is an active SDL_Plotter, output mode is SDL
         * postcondition: A new line is drawn on the plotter. 
         *                Doesn't update the screen.
         */
        void drawLine(point pos1, point pos2, color color, int size);

        /*
         * description: Uses plotter to draw a hexagon with centrepoint pos
         *              borderColor and fillColor determine the colours of the
         *              outline and area of the hexagon respectively
         *              Radius is the hexagon's radius
         * return: void
         * precondition: Plotter is an active SDL_Plotter, output mode is SDL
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
         * precondition: Plotter is an active SDL_Plotter, output mode is SDL
         *               A hexagon with centre at pos of radius radius exists
         * postcondition: Existing hexagon is edited to be filled with color
         */
        void fillHexagon(color color, point pos, int radius);
        /*
         * description: Takes in a string and displays it on the screen with
         *              the specified parameters color, position of the first
         *              letter, and font size. Uses the drawLetter() function.
         * return: void
         * precondition: There is an existing plotter object, output mode is SDL
         * postcondition: The string is written onto the screen's memory
         *
         */
        void drawWord(color col, point startPos, int size, std::string word,
                bool centered = false, bool clearBehind = true);
        /*
         * description: Utilizes charPlotter struct and draws lines between
         *              pointPairs.
         * return: void
         * precondition: There is an existing SDL_Plotter object, output
         *                  mode is SDL
         * postcondition: A letter is drawn on the screen
         *
         */
        void drawLetter(const color& col, point pos, int size, char ch);
        /*
         * description: clears text with hardcoded coordinates with
         * background color.
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: the text was overwritten with the
         * background colour
         *
         */
        void clearText();

        /*
         * description: draws a box on the plotter
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: a box of the specified parameters is drawn                            
         */
        void makeBox(point pos, color col, color outlineColor,
                int l, int w, int outline);

        /*
         * description: draws all the buttons from a button vector
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: All of the buttons inside of the button 
         *                list are drawn according to their parameters
         */
        void drawButtons(std::vector<button> buttons);

    public:
        /*
         * description: constructs SDLOutput with the Window Manager
         * return: N/A
         * precondition: none
         * postcondition: SDLOutput is created
         */
        SDLOutput (WindowManager* wm);
        /*
         * description: destructor
         * return: N/A
         * precondition: SDLOutput object exists
         * postcondition: Existing object is deleted
         */
        ~SDLOutput();
        /*
         * description: Displays the main menu and its buttons
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: The main menu, including the menu banner and 
         *                 its buttons are drawn
         */
        void mainMenu();
        /*
         * description: Displays the pause menu and its buttons
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: The pause menu, including the menu banner and
         *                 its buttons are drawn
         */
        void outputPauseMenu();
        /*
         * description: Displays the help menu and its buttons
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: The help menu, including the menu banner,
         *                 the help text, its buttons are drawn
         */
        void outputHelpMenu();
        /*
         * description: Draws the header that appears on the menus: Game title,
         *              GCC and hexagon designs.
         * return: void
         * precondition: a plotter object exists, output mode is SDL
         * postcondition: The header is drawn        
         */
        void outputMenuHeader();
        /*
         * description: Draws the board of hexagons including the cell owners
         * return: void
         * precondition: a plotter object exists, output mode is SDL, the GUI
         *              is on the game screen and not in a menu.
         * postcondition: The board representing the current state of
         *              the game is drawn
         */
        void outputHexBoard(const GameLogic& gl);
        /*
         * description: Draws gameplay information and game updates on each
         *              frame Timer, Current Player, draws newly claimed hexes
         * return: void
         * precondition: a plotter object exists, output mode is SDL,
         *              the GUI is on the game screen and not in a menu,
         *              the game is active
         * postcondition: a frame is drawn with the relevant information
         */
        void output(const GameLogic& gl, const Move& lastValidMove);
};

#endif
