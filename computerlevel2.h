#ifndef COMPUTERLEVEL2_H
#define COMPUTERLEVEL2_H

#include <vector>
#include "move.h"

// stores potential moves
struct Level2MoveEvaluation {
    Move move;
    bool givesCheck = false;
};

// picks the level 2 computer player's preferred move
Move chooseLevel2(const std::vector<Level2MoveEvaluation> &evaluations);

#endif
