/*
 * Author: Sam D'Agostino, Dominic Bassi
 * Assignment Title: UI Buttons
 * Assignment Description: A Class storing data for clickable
 * on-screen buttons
 * Due Date: 12/04/2026
 * Date Created: 12/04/2026
 * Date Last Modified: 12/04/2026
 */
#include "SDL_Plotter.h"
#include <string>

enum instructions : size_t{
    QUIT = 1,
    HELP = 2,
    PAUSE = 3,
    GO_TO_MAIN_MENU = 4,
    RESTART = 5
};

class button {
    private:
        int l;
        int w;
        std::string text;
        point pos;
        color bodyColor;
        color borderColor;
        int borderThickness;
        size_t returnCode;

    public:
        /*
        * description: constructor
        * return: none
        * precondition: none
        * postcondition: A new button object is created
        * 
        */
        button(int ret, int len, int wid, std::string txt,
                point p, color bodyC, color borderC, int border) {
            l = len;
            w = wid;
            text = txt;
            pos = p;
            bodyColor = bodyC;
            borderColor = borderC;
            borderThickness = border;
            returnCode = ret;
        };

        /*
        * description: Simple getter for length l
        * return: int
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        int getLength() {return l;}

        /*
        * description: Simple getter for width w
        * return: int
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        int getWidth() {return w;}

        /*
        * description: Simple getter for position pos
        * return: point
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        point getPosition() {return pos;}

        /*
        * description: Simple getter for Fill Color bodyColor
        * return: color
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        color getBodyColor() {return bodyColor;}

        /*
        * description: Simple getter for borderColor
        * return: color
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        color getBorderColor() {return borderColor;}

        /*
        * description: Simple getter for borderThickness
        * return: int
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        int getBorderThickness() {return borderThickness;}

        /*
        * description: Simple getter for return code
        * return: size_t
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        size_t getReturnCode() {return returnCode;}

        /*
        * description: Checks if a click happened within the area of the button
        * return: bool
        * precondition: This object exists
        * postcondition: true is returned if the point was inside the button
        * 
        */
        bool clickInside(point click) {
            bool inside = false;
            point topLeft = pos;
            topLeft.x -= l/2;
            topLeft.y -= w/2;

            point bottomRight = pos;
            bottomRight.x += l/2;
            bottomRight.y += w/2;

            if(click.x >= topLeft.x && click.x <= bottomRight.x &&
                    click.y >= topLeft.y && click.y <= bottomRight.y) {
                inside = true;
            }

            return inside;
        }

        /*
        * description: Simple getter for text
        * return: std::string
        * precondition: This object exists
        * postcondition: no change
        * 
        */
        std::string getText() {return text;}




};
