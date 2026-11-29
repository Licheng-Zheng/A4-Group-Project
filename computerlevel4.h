#ifndef COMPUTERLEVEL4_H
#define COMPUTERLEVEL4_H

#include <memory> 
#include <vector> 
#include "move.h"
#include "board.h" 

using namespace std; 

struct MoveEvaluation4 {
    Move move;
    int capturedPieceValue;
    int recapturedPieceValue;
    bool givesCheck;
};

// goes through all the moves and fills out the MoveEvaluation 4 structs for each vector. 
Move chooseLevel4(Board &board, int botColor);

#endif