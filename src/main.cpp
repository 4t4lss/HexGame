/*
 * Author: Brennan Ellis
 * Assignment Title: Hex Game
 * Assignment Description: The main loop of the game. Controls passing
 *  information between the input, game logic, and output.
 * Due Date: 12/04/2026
 * Date Created: 10/23/2026
 * Date Last Modified: 12/04/2026
 */

#include "GameObjects.h"
#include "GameLogic.h"
#include "TestInput.h"
#include "TestOutput.h"
#include "WindowManager.h"
#include "SDLInput.h"
#include "SDLOutput.h"

/*
 * Data Abstraction:
 * Instantiates the input and output classes. For Milestone 2, only
 * uses test input and output. Asserts that argc > 1 to test for "--test"
 *
 * Instantiates the board with a given size from the input.
 *  
 * Input: 
 * Gets the inputted move containing the Row, Column, and Player
 *  
 * Process:
 * Passes the inputted move into game logic to determine its validity. 
 * If the move is valid, write the move onto the game board.
 *  
 * Output: 
 * Output the move. Will output if the move is rejected or accepted,
 * the next player's turn, and the hash of the board.
 *  
 * Assumptions: 
 * Test Input files will begin with a single number dictating the size of the
 * board. Every row after that will contain 3 numbers representing the player,
 * the row, and the column of a move.
 */

bool testMode;

void hexGame(InputInterface* input, OutputInterface* output, GameLogic& game, WindowManager* wm, Move& move);
void mainMenu(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm);
void resultsScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm);
void pauseScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm);
void helpScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm);
void gameButtons(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm);

int main(int argc, char* argv[]) {
    //Data Abstraction
    InputInterface* input;
    OutputInterface* output;
    WindowManager* wm = nullptr;
    int msPerMove = 0;
    SDLOutput* sdlOut;
    SDLInput* sdlIn;
    if(argc > 1) {
        input = new TestInput();
        output = new TestOutput(std::cout);
        testMode = true;
    }
    else {
        wm = new WindowManager();
        input = new SDLInput(wm);
        output = new SDLOutput(wm);
        msPerMove = 15000;
        testMode = false;
        wm->changeScene(MAIN_MENU);
        sdlOut = dynamic_cast<SDLOutput*>(output);
        sdlIn = dynamic_cast<SDLInput*>(input);
    }

    GameLogic game(msPerMove);

    if(testMode) {
        game.newGame(input->getBoardSize());
    }

    Move move;
    while(input->isRunning()) { //While the window is open
        if(testMode) {
            hexGame(input,output,game,wm,move);
        }
        else {
            switch (wm->getScene()) {
                case HEX_BOARD:
                    gameButtons(sdlIn,sdlOut,game,wm);
                    hexGame(input,output,game,wm,move);
                    break;
                case MAIN_MENU:
                    mainMenu(sdlIn,sdlOut,game,wm);
                    break;
                case RESULTS_SCREEN:
                    resultsScreen(sdlIn,sdlOut,game,wm);
                    break;
                case HELP_SCREEN:
                    helpScreen(sdlIn,sdlOut,game,wm);
                    break;
                case PAUSE_MENU:
                    pauseScreen(sdlIn,sdlOut,game,wm);
                    break;
            }
        }
    }

    delete input;
    delete output;
    delete wm;
    return 0;
}

void hexGame(InputInterface* input, OutputInterface* output, GameLogic& game, WindowManager* wm, Move& move) {
    //User Input
    bool moveExists = input->getMove(move);
    if(moveExists) {
        if(!testMode){
            move.p = game.getCurrentPlayer();
        }

        //Data Processing
        if(game.validateMove(move)) {
            game.writeMove(move);
            game.nextTurn();
        }
    }
    if(!testMode && game.decreaseTimer(wm->MSPF)) {
        game.nextTurn();
    }

    //std::cout << game.getTimer() << std::endl;

    //Output
    output->output(game, move);
}

void mainMenu(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    output->outputMenu();

    size_t boardSize = input->getBoardSize();

    if(boardSize == QUIT) {
        wm->setQuit(true);
    }
    else if(boardSize >= 5) {
        wm->changeScene(HEX_BOARD);
        game.newGame(boardSize);
        wm->newSize(boardSize);
        output->outputHexBoard(game);
    }
}

void resultsScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    output->outputMenu(game.getWinner());

    size_t instruction = input->getInstruction();
    if(instruction == QUIT) {
        wm->setQuit(true);
    }
    else if(instruction == RESTART) { 
        wm->changeScene(HEX_BOARD);
        game.newGame(game.getBoardSize());
        output->outputHexBoard(game);
    }
    else if(instruction == GO_TO_MAIN_MENU) {
        wm->changeScene(MAIN_MENU);
    }
}

void gameButtons(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    output->outputMenu();

    size_t instruction = input->getInstruction();
    if(instruction == PAUSE) { 
        wm->changeScene(PAUSE_MENU);
        std::cout << "In switch for game buttons\n";
    }
    else if(instruction == HELP) {
        wm->changeScene(HELP_SCREEN);
    }
}

void helpScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    size_t instruction = input->getInstruction();
    if(instruction == PAUSE){
        wm->changeScene(HEX_BOARD);
        output->outputHexBoard(game);
    }
    output->outputMenu();
}

void pauseScreen(SDLInput* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    size_t instruction = input->getInstruction();
    if(instruction == PAUSE){
        wm->changeScene(HEX_BOARD);
        output->outputHexBoard(game);
    }else if(instruction == GO_TO_MAIN_MENU){
        wm->changeScene(MAIN_MENU);
    }else if(instruction == QUIT){
        wm->setQuit(true);
    }

    output->outputMenu();
}
