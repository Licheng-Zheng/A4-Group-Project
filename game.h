#ifndef GAME_H
#define GAME_H
#include <iostream>
#include <string>
#include <vector>
#include "move.h"
#include "board.h"
#include "movehistory.h"
#include "openings.h"

const int PLAYING = 0;
const int W_Win = 1;
const int B_Win = 2;
const int DRAW = 3;

enum class PlayerType {
    Human,
    Computer1,
    Computer2,
    Computer3,
    Computer4
};

class Game {
    Board board;
    MoveHistory history;
    Openings openingBook;
    std::vector<Move> playedMoves;
    PlayerType players[2];
    int colour;
    int state;
    std::ostream &out;

    //prints out checks and checkmates,etc (DOES NOT CHECK FOR THEM, USES THE CHECK FUNCTION TO PRINT STATUS)
    void printStatus();

    //0 for human, 1-4 for computer levels
    int level(int player) const;

    public:
        Game(PlayerType white, PlayerType black, const Board &start, int firstTurn, std::ostream &out, bool useOpeningBook);
        bool isComputerTurn() const;
        bool computerMove();
        bool move(const Move&m);
        bool undoMove();
        void endGame();
        int getState() const;
        int getTurn() const;
	void setOpeningBookEnabled(bool enabled);
	void printHistory() const;
};

#endif
