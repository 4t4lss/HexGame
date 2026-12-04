/*
 * Author: Shawn Douglas
 * Assignment Title: Test Input
 * Assignment Description: implements TestInput.h
 * Due Date: 12/04/2026
 * Date Created: 10/23/2026
 * Date Last Modified: 12/04/2026
 */

#include "TestInput.h"

TestInput::TestInput() {
}

TestInput::~TestInput() {
}

bool TestInput::getMove(Move& move) {
    int row, col;
    int player;


    std::cin >> player >> row >> col;
    move.c = Cell(row,col);
    move.p = static_cast<Player>(player);

    //std::cout << "Player: " << player+0 << " at "
    //<< row << " " << col << std::endl;

    return true; //A move always exists in test mode
}

size_t TestInput::getBoardSize() {
    int size;

    std::cin >> size;

    return size;
}

bool TestInput::isRunning() {
    std::cin.ignore();
    return std::cin.peek() != EOF;
}

