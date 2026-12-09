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
        button(int ret, int len, int wid, std::string txt, point p, color bodyC, color borderC, int border) {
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
