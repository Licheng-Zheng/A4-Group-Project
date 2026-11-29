#include "move.h" 
#include <memory>
#include <vector>
#include <stdexcept> 
#include <algorithm> 

#include "piece.h" 
#include "computerlevel4.h"

// for the choosing function at the end if everything is the same 
#include "computerlevel1.h"


using namespace std; 



// a helper function, does not need to be declared elsewhere because it is only called here 

// for the value of the piece (not always accurate because does not take into account position)
int getPieceValue(char piece) {
    if (piece == 'P') {
        return 1;
    } else if (piece == 'p') {
        return -1;
    } else if (piece == 'N' || piece == 'B') {
        return 3;
    } else if (piece == 'n' || piece == 'b') {
        return -3;
    } else if (piece == 'R') {
        return 5;
    } else if (piece == 'r') {
        return -5;
    } else if (piece == 'Q') {
        return 9;
    } else if (piece == 'q') {
        return -9;
    } else if (piece == 'K') {
        return 200;
    } else if (piece == 'k') {
        return -200;
    }

    return 0; 
}


int evaluateBoard(const Board &board, int botColor) {
    int score = 0; 

    // add up the score of the board 

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            Position pos{r, c};
            const Piece *p = board.getPieceAt(pos); 

            if (p == nullptr) {
                continue; 
            }

            char piece_char = p -> getSymbol(); 
            score += getPieceValue(piece_char);
        }
    }
    // returns the piece values of every piece on the board. Kings balance out, will only important when the king is in danger (which is what we want an evaluator to notice)
    // white wants positive, black wants negative
    if (botColor == 0) {
        return score;
    } 
    return -score; 
}

// the method that I was planning for level 4 is what level 3 is :| 
// Make it look foward for the move a couple times. Essentially level 3, but I run to move collector on it for the top couple of moves, and then I choose the best one
Move chooseLevel4(Board &board, int botColour) {
    // all the allowed moves, then iterate through them to find the ones that will have the best outcome for the next move
    vector<Move> selfMoves = board.getLegalMoves(botColour);

    if (selfMoves.empty()) {
        // if we check for checkmate first, then this will never happen, because there being no moves is one of the checks for checkmate, stalemate
        throw runtime_error("no moves, this should never happen"); // this is what level 3 used, so i put this here too 
        
    }

    int opponentColour = 1 - botColour; // Ingenius :D

    int bestOverallScore = -10000; // super negative score, so that any move will be better

    vector<Move> bestMoves; 

    for (Move &selfMove : selfMoves) {
        // for ever move in self moves, we simulate the moves, then figure out the best move to be made by the opponent
        Board boardAfterMove = board; // copying board to simulate it and see opponents move

        boardAfterMove.movePiece(selfMove, botColour); 

        vector<Move> opponentMoves = boardAfterMove.getLegalMoves(opponentColour); 

        int worstScoreAfterOpponent = 10000; // any move the opponent has available to them will be better than this 

        if (opponentMoves.empty()) {
            // meaning that they are in checkmate 
            if (boardAfterMove.isInCheck(opponentColour)) {
                return selfMove; 
                // this is the best move because it wins you the game
            } else {
                worstScoreAfterOpponent = 0; // only the best move if it leads to us moving material 
            }
        } else  {
            // figure out the opponents best move   
            for (Move &oppMove : opponentMoves) {
                Board boardAfterReply = boardAfterMove; 
                boardAfterReply.movePiece(oppMove, opponentColour); 

                int replyScore = evaluateBoard(boardAfterReply, botColour); 
                worstScoreAfterOpponent = min(worstScoreAfterOpponent, replyScore);
            }
        }

        if (worstScoreAfterOpponent > bestOverallScore) {
            bestOverallScore = worstScoreAfterOpponent; 
            bestMoves.clear();
            bestMoves.push_back(selfMove); 
        } else if (worstScoreAfterOpponent == bestOverallScore) {
            bestMoves.push_back(selfMove); // if the resulting position is equal in terms of the evaluation function, then we just choose between them randomly
        }
    }   
    return chooseLevel1(bestMoves);
}
