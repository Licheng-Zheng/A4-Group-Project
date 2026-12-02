#include "pawn.h"
#include "piece.h"
#include "board.h"
#include <vector> 
using namespace std; 


Pawn::Pawn(int colour, Position pos) : Piece{colour, pos} {}

// need to create the move class as well
vector<Move> Pawn::getValidMoves(const Board &board) const {
    // this needs to simulate all the possible moves for the piece to do, then check if it results in a position that is not doable

    // need completely custom code essentially because capturing and movement are different 
    vector<Move> moves; 
    vector<Position> possiblePositions; 

    Position start = getPosition(); 
    int myColour = getColour(); 

    int dir; 
    int startRow; 
    int promotionRow; 

    // setting up the information depending on where the items are
    if (myColour == 0) { 
        dir = -1;
        startRow = 6;
        promotionRow = 0;
    } else {
        dir = 1;
        startRow = 1;
        promotionRow = 7;
    }

    // checking if the pawn can move forward 
    int oneStepRow = start.row + dir;
    if (oneStepRow >= 0 && oneStepRow < 8) {
        Position oneStep{oneStepRow, start.col};

        // can only move onto an empty square (to move forward)
        if (board.getPieceAt(oneStep) == nullptr) {
            possiblePositions.push_back(oneStep);

            int twoStepRow = start.row + (2 * dir);
            if (!getHasMoved() && start.row == startRow && twoStepRow >= 0 && twoStepRow < 8) {
                Position twoStep{twoStepRow, start.col};
                // already checked if the space directly forward is clear for onestep
                if (board.getPieceAt(twoStep) == nullptr) {
                    possiblePositions.push_back(twoStep);
                }
            }
        }
    }

    // checking if the pawn can capture something 

    // the columns that captures can happen on 
    int captureRow = start.row + dir;
    int captureCols[2] = {start.col - 1, start.col + 1};

    for (int i = 0; i < 2; ++i) {
        int col = captureCols[i];

        // Make sure the diagonal square is on the 8x8 board
        if (captureRow >= 0 && captureRow < 8 && col >= 0 && col < 8) {
            Position target{captureRow, col};
            const Piece *occupant = board.getPieceAt(target);

            // Check if there is an enemy piece on that diagonal square
            if (occupant != nullptr && occupant->getColour() != myColour) {
                Board tempBoard = board;
                tempBoard.removePiece(start);
                tempBoard.placePiece(make_unique<Pawn>(*this), target);

                // Verify King safety before adding the capture
                if (!tempBoard.isInCheck(myColour)) {
                    if (target.row == promotionRow) {
                        char promoPieces[4] = {'Q', 'R', 'B', 'N'};
                        for (int j = 0; j < 4; ++j) {
                            moves.push_back(Move{start, target, promoPieces[j]});
                        }
                    } else {
                        moves.push_back(Move{start, target});
                    }
                }
            }
        }
    }
    
    // why is hte pawn the hardest one 

    Position epTarget = board.getEnPassantTarget();

    // right next to the poisition 
    if (epTarget.row >= 0 && epTarget.col >= 0 &&
        epTarget.row == start.row + dir &&
        (epTarget.col == start.col - 1 || epTarget.col == start.col + 1)) {

        // checking king safety 
        Board tempBoard = board;
        tempBoard.removePiece(start);
        tempBoard.removePiece(Position{start.row, epTarget.col}); 
        tempBoard.placePiece(make_unique<Pawn>(*this), epTarget);

        if (!tempBoard.isInCheck(myColour)) {
            moves.push_back(Move{start, epTarget});
        }
    }
    
    //converts to moves
    for (Position target : possiblePositions) {
        Board temp = board;
        temp.removePiece(start);
        temp.placePiece(make_unique<Pawn>(*this), target);

        if (!temp.isInCheck(myColour)) {
            if (target.row == promotionRow) {
                char promoPieces[4] = {'Q', 'R', 'B', 'N'};
                for (int j = 0; j < 4; ++j) {
                    moves.push_back(Move{start, target, promoPieces[j]});
                }
            } else {
                moves.push_back(Move{start, target});
            }
        }
    }

    return moves; 
} 


char Pawn::getSymbol() const {
    if (colour == 1) {
        return 'p'; 
    }
    return 'P'; 
}
