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
        int returnCode;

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
        int getReturnCode() {return returnCode;}

        std::string getText() {return text;}




};
