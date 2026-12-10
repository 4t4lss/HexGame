/*
 * Author: Sam D'Agastino
 * Assignment Title: Char Plotter
 * Assignment Description: Plots characters through SDL
 * Due Date: 12/04/2026
 * Date Created: 12/02/2026
 * Date Last Modified: 12/04/2026
 */
#include <vector>
#include "SDL_Plotter.h"
#include <cmath>
#include <string>

using namespace std;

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

    /*
     * description: Stores the inputted character as well as a vector
     * of points determined by accessing a rom
     * precondition: char is alphanumeric, a space, or .!?_:
     * postcondition: points will contain the currect pairs of points
     * needed to draw the character
     */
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
            case '?':
                this->points = {
                    //pointPair(point(-1,0), point(-1,-1)),
                    pointPair(point(-1,-1), point(1,-1)),
                    pointPair(point(1,-1), point(1,0)),
                    pointPair(point(1,0), point(0,0)),
                    pointPair(point(0,1), point(0,1))
                };
                break;
            case '#':
                this->points = {
                    pointPair(point(-1,-1), point(-1,1)),
                    pointPair(point(1,-1), point(1,1))
                };
                break;
            default:
                this->points = {pointPair(point(-1,1), point(1,1))};
                break;
        }
    }
};
/*
 * (-1,-1) ---- (0,-1) ---- (1,-1)
 *    |           |            |
 * (-1, 0) ---- (0, 0) ---- (1, 0)
 *    |           |            |
 * (-1, 1) ---- (0, 1) ---- (1, 1)
*/