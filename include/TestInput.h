/*
 * Author: Shawn Douglas
 * Assignment Title: Test Input
 * Assignment Description: Gets input for test mode by reading from cin
 * Due Date: 12/04/2026
 * Date Created: 10/23/2026
 * Date Last Modified: 12/04/2026
 */
#ifndef TEST_INPUT
#define TEST_INPUT

#include "GameObjects.h"
#include "InputInterface.h"
#include <iostream>
#include <cassert>

class TestInput : public InputInterface {
    private:
    public:
        /*
         * description: default constructor
         * return: none
         * precondition: none
         * postcondition: none           
         * 
         */
        TestInput();

        /*
         * description:  destructor
         * return: none
         * precondition: none
         * postcondition: object is destructed        
         * 
         */
        ~TestInput();

        /*
         * description: reads move from test input
         *              into cell object
         * return: Cell
         * precondition: cin must contain input
         * postcondition: input data is read into Cell object
         */
        bool getMove(Move& m);

        /*
         * description: reads the board size from test input
         * return: int
         * precondition: cin must contain input
         * postcondition: board size is read from input file              
         * 
         */
        size_t getBoardSize();

        bool isRunning();
};
#endif
