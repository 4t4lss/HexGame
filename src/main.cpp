/*
 * Author: Brennan Ellis
 * Assignment Title: Hex Game
 * Assignment Description: The main loop of the game. Controls passing
 *  information between the input, game logic, and output.
 * Due Date: 11/13/2026
 * Date Created: 10/23/2026
 * Date Last Modified: 11/06/2026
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

void hexGame(InputInterface* input, OutputInterface* output, GameLogic& game, WindowManager* wm);
void mainMenu(InputInterface* input, SDLOutput* output, GameLogic& game, WindowManager* wm);

int main(int argc, char* argv[]) {
    //Data Abstraction
    InputInterface* input;
    OutputInterface* output;
    WindowManager* wm = nullptr;
    int msPerMove = 0;
    SDLOutput* casted;
    if(argc > 1) {
        input = new TestInput();
        output = new TestOutput(std::cout);
        testMode = true;
    }
    else {
        wm = new WindowManager();
        input = new SDLInput(wm);
        output = new SDLOutput(wm);
        msPerMove = 10000;
        testMode = false;
        wm->changeScene(MAIN_MENU);
        casted = dynamic_cast<SDLOutput*>(output);
    }

    GameLogic game(msPerMove);

    if(testMode) {
        game.newGame(input->getBoardSize());
    }

    while(input->isRunning()) { //While the window is open
        if(testMode) {
            hexGame(input,output,game,wm);
        }
        else {
            switch (wm->getScene()) {
                case MAIN_MENU:
                    mainMenu(input,casted,game,wm);
                    break;
                case HEX_BOARD:
                    hexGame(input,output,game,wm);
                    break;
                case HELP_SCREEN:
                case PAUSE_MENU:
                case RESULTS_SCREEN:
                    break;
            }
        }
    }

    delete input;
    delete output;
    delete wm;
    return 0;
}

void hexGame(InputInterface* input, OutputInterface* output, GameLogic& game, WindowManager* wm) {
    //User Input
    Move move;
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

void mainMenu(InputInterface* input, SDLOutput* output, GameLogic& game, WindowManager* wm) {
    output->mainMenu();

    size_t boardSize = input->getBoardSize();

    if(boardSize >= 5) {
        cout << boardSize << endl;
        game.newGame(boardSize);
        wm->newSize(boardSize);
        output->outputHexBoard(game);
        wm->changeScene(HEX_BOARD);
        cout << game.getBoardSize();
    }
    if(boardSize == 1) {
        wm->setQuit(true);
    }
}
