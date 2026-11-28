#include "computerlevel2.h"
#include "computerlevel1.h"
#include <stdexcept>

// determines the score of a move
int getLevel2Score(const Level2MoveEvaluation &evaluation) {
    int score = 0;

    // level 2 prefers to capture pieces
    if (evaluation.move.isCapture) {
        score += 1;
    }

    // and to give checks
    if (evaluation.givesCheck) {
        score += 1;
    }

    return score;
}

Move chooseLevel2(const std::vector<Level2MoveEvaluation> &evaluations) {
    if (evaluations.empty()) {
        throw std::runtime_error("No legal moves available");
    }

    int bestScore = -1;
    std::vector<Move> bestMoves;

    // finds the moves with the highest score
    for (const Level2MoveEvaluation &evaluation : evaluations) {
        int score = getLevel2Score(evaluation);

        if (score > bestScore) {
            bestScore = score;
            bestMoves.clear();
            bestMoves.push_back(evaluation.move);
        } else if (score == bestScore) {
            bestMoves.push_back(evaluation.move);
        }
    }

    // chooses a random highest scoring move
    return chooseLevel1(bestMoves);
}
