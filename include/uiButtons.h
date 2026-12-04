/*
 * Author: Sam D'Agostino
 * Assignment Title: UI Buttons
 * Assignment Description: A Class storing data for clickable
 * on-screen buttons
 * Due Date: 12/04/2026
 * Date Created: 12/04/2026
 * Date Last Modified: 12/04/2026
 */
#include "SDL_Plotter.h"
#include <string>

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

        int getLength() {return l;}
        int getWidth() {return w;}
        point getPosition() {return pos;}
        color getBodyColor() {return bodyColor;}
        color getBorderColor() {return borderColor;}
        int getBorderThickness() {return borderThickness;}
        size_t getReturnCode() {return returnCode;}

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

        std::string getText() {return text;}




};
