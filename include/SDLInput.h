#ifndef SDL_INPUT
#define SDL_INPUT

#include "WindowManager.h"
#include "GameObjects.h"
#include "InputInterface.h"

class SDLInput : public InputInterface {
    private:
        WindowManager* wm;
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
        size_t getInstruction();
        bool isRunning();
};

#endif
