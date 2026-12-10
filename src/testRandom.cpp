#include "GameObjects.h"
#include "GameLogic.h"
#include "TestInput.h"
#include "TestOutput.h"
#include <cstdlib>
#include <fstream>

using namespace std;

const int   MIN_SIZE = 5,
            MAX_SIZE = 19,
            MAX_SAVED_FILES = 20,
            EXTRA_MOVES = 20;

// Helpers: 
/*
 * description: converts text made only of digits into an integer
 * return: int
 * precondition: expects only positive numbers, text ends with '\0'
 * postcondition: none
 */
int stringToInt(const char text[]) {
    int value = 0;
    bool valid = text[0] != '\0';
    int i = 0;

    while (text[i] != '\0' && valid)  {
        if (text[i] >= '0' && text[i] <= '9') {
            value = value * 10 + (text[i] - '0');
        }
        else {
            valid = false;
        }
        i++;
    }

    if (!valid) {
        value = -1;
    }
    return value;
}

int randomInt(int low, int high) {
    return low + rand() % (high - low + 1);
}

string makeMoveLine(int player, int row, int col) {
    ostringstream line;
    line << player << " " << row << " " << col << "\n";
    return line.str();
}

/*
 * makeGame()
 * Creates a test file filled with procedurally random inputs
 * 70%: Normal move - plays correct player on next empty cell
 * 10%: Wrong player - plays next empty cell with the opposite player
 * 5%: Taken cell - plays the right player but claims a claimed cell
 * 10%: OOB - plays a cell with full random coordinates
 * 5%: Invalid Player - plays a player number that is random
 * 
 * return: string
 * returns an osstream with a randomized game inside.
*/
string makeGame(){
    ostringstream gameString;

    int boardSize = randomInt(MIN_SIZE, MAX_SIZE);
    gameString << boardSize << "\n";

    //Place all cells into a vector
    vector<Cell> cells;
    for (int r = 0; r < boardSize; r++) {
        for (int c = 0; c < boardSize; c++) {
            cells.push_back(Cell(r, c));
        }
    }

    //Shuffle cells
    for(int i = cells.size() - 1; i > 0; i--){
        //Visit each cell in vector and swap it with a random index
        int j = randomInt(0,i);
        Cell temp = cells[i];
        cells[i] = cells[j];
        cells[j] = temp;
    }

    size_t next = 0;                        // next cell in vector index
    int player = 1;                         //next player
    int extra = randomInt(0,EXTRA_MOVES);   //number of moves after cells run out

    while (next < cells.size() || extra > 0){
        //between 1 & 100 to easily understand percents
        int roll = randomInt(1, 100);
        int row = randomInt(0, boardSize - 1);
        int col = randomInt(0, boardSize - 1);

        if (next >= cells.size()) {
            gameString << makeMoveLine(randomInt(1, 2), row, col);
            extra--;
        }
        else if (roll <= 70) {
            //70% chance to make normal move
            gameString << makeMoveLine(player, cells[next].row, cells[next].col);
            next++;
            player = 3 - player;
        }
        else if (roll <= 80) {
            //75-85 | 10% chance to use the other player
            gameString << makeMoveLine(3 - player, row, col);
        }
        else if (roll <= 85 && next > 0) {
            // 5% chance to take a cell thats already taken
            Cell taken = cells[randomInt(0, next - 1)];
            gameString << makeMoveLine(player, taken.row, taken.col);
        }
        else if (roll <= 95) {
            // 5% chance to move out of bounds
            int which = randomInt(1, 3);
            if (which == 1 || which == 3) {
                row = rand();
            }
            if (which == 2 || which == 3) {
                col = rand();
            }
            gameString << makeMoveLine(player, row, col);
        }
        else {
            // Player number that is not 1 or 2
            gameString << makeMoveLine(rand(), row, col);
        }
    }
    return gameString.str();
}

/*
 * saveText()
 * Saves a string to a file.
 *
 * return: bool
 * returns a bool, true if the file successfully opened.
 */
bool saveText(const string& fileName, const string& text){
    ofstream file(fileName);
    bool opened = false;
    if (file.is_open()){
        file << text;
        opened = true;
        file.close();
    }
    return opened;
}

/*
 * logLine()
 * Appends a line to the end of a file
 * 
 * return: void
 */
void logLine(const string& fileName, const string& line){
    ofstream file(fileName, ios::app);
    file << line << "\n";
}

/*
 * play()
 * Runs through a testfile, this is what will run through and test game functions like
 *      validateMove, writeMove, nextTurn, output, et cetera.
 *
 * return: bool
 * Returns if there was an issue
 */
bool play(const string& gameString, ostream& gameOut, Player& winner, string& exeptionMessage){
    bool noIssue = true;
    istringstream input(gameString);

    try{
        TestOutput output(gameOut);
        GameLogic game(0);
        int size;
        input >> size;
        game.newGame(size);

        //Test mode run loop
        int player, row, col;
        while (input >> player >> row >> col) {
            Move move;
            move.c = Cell(row, col);
            move.p = static_cast<Player>(player);
            if (game.validateMove(move)) {
                game.writeMove(move);
                game.nextTurn();
            }

            output.output(game, move);
        }
        winner = game.getWinner();
    }
    catch(const exception& caughtExcpt){
        noIssue = false;
        exeptionMessage = caughtExcpt.what();
    }
    return noIssue;
}

int main(int argc, char *argv[]) {
    int exitCode = 0;

    if(argc != 4) {
        cout << "testRandom | [seed] [games] [logFolder]" << endl;
        exitCode = 1;
    }
    else{
        //Seed and games are expected to be whole numbers
        int seed = stringToInt(argv[1]);
        int games = stringToInt(argv[2]);
        string folder = argv[3];

        srand(seed);

        int countGames = 1;
        int p1Wins = 0, p2Wins = 0;

        //Track exceptions and saved problematic test games
        int exceptions = 0, savedTests = 0;

        while(countGames <= games){
            string gameString = makeGame();
            //Save the created test file to the current game test file
            bool saved = saveText(folder + "/curr_game.txt", gameString);

            if(!saved){
                cout << "Failed to write to file. Folder: " << folder << endl;
                exitCode = 1;
                countGames = games+1;   //End while
            }
            else{
                //Prepare to run a game
                ostringstream gameOut;
                Player winner = NONE;
                string exceptionMessage;
                //play game
                bool noIssue = play(gameString, gameOut, winner, exceptionMessage);

                //track wins
                if (winner == PLAYER1) {
                    ++p1Wins;
                }
                else if (winner == PLAYER2) {
                    ++p2Wins;
                }

                if(!noIssue){
                    ++exceptions;
                    ostringstream issueInfo;
                    issueInfo << "Seed: " << seed << ", Game number: " << countGames <<
                        " -> Exception: " << exceptionMessage;
                    
                    if(savedTests < MAX_SAVED_FILES){
                        ostringstream fname;
                        fname << folder << "/seed" << seed << "_game" << countGames << ".txt";
                        saveText(fname.str(), gameString);
                        ++savedTests;

                        issueInfo << endl << fname.str();
                    }
                    logLine(folder + "/issues.log", issueInfo.str());
                }

                ++countGames;
            }
        }

        if(exitCode == 0){
            ostringstream batchSummary;
            batchSummary << "Generated and tested a batch of " << games << " procedural test files.\nBATCH STATS:\n" <<
                "Seed: " << seed << "\nWins: " << p1Wins << " - " << p2Wins << "\nExceptions encountered: " << exceptions << endl << endl;
            
            logLine(folder + "/summary.log", batchSummary.str());
        }
        if(exceptions > 0){
            exitCode = 2;
        }
    }

    return exitCode;
}