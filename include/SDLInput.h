/*
 * Author: Shawn Douglas & Andres Cardinas
 * Assignment Title: SDL Input
 * Assignment Description: Gets Input Through Clicks from SDL_Plotter
 * Due Date: 12/04/2026
 * Date Created: 11/16/2026
 * Date Last Modified: 12/04/2026
 */
#ifndef SDL_INPUT
#define SDL_INPUT

#include "WindowManager.h"
#include "GameObjects.h"
#include "InputInterface.h"

class SDLInput : public InputInterface {
    private:
        WindowManager* wm;
        point lastClick;
    public:
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
         */
        SDLInput (WindowManager* wm);
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
         */
        ~SDLInput();
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
         */
        bool getMove(Move& m);
        /*
         * description:
         * return: 
         * precondition:
         * postcondition:                                                   
         */
        size_t getBoardSize();
        size_t getHelp();
        size_t getInstruction();
        bool isRunning();
};

#endif
