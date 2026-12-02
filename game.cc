#include "game.h"
#include "computerlevel1.h"
#include "computerlevel2.h"
#include "computerlevel3.h"
#include "computerlevel4.h"

Game::Game(PlayerType white, PlayerType black, const Board &start, int firstTurn, std::ostream &out, bool useOpeningBook)
    : board{start}, players{white, black}, colour{firstTurn}, state{PLAYING}, out{out} {
    openingBook.setEnabled(useOpeningBook);
    out << board;
    printStatus(); // checks initial position for game end condition
}

bool Game::move(const Move &m) {
    if (!board.isLegalMove(m, colour)) return false;

    // saves the board before making a successful move
    history.saveState(board, colour);

    if (!board.movePiece(m, colour)) {
        history.undoMove(board, colour);
        return false;
    }

    playedMoves.push_back(m);

    out << board;
    colour = colour==0 ? 1 : 0;
    printStatus();
    return true;
}

// undoes the most recent move
bool Game::undoMove() {
    if (!history.undoMove(board, colour)) {
        return false;
    }

    if (!playedMoves.empty()) {
        playedMoves.pop_back();
    }

    state = PLAYING;
    out << board;
    printStatus();

    return true;
}

void Game::printStatus() {
    std::string player = (colour == 0) ? "White" : "Black";
    std::string other = (colour == 0) ? "Black" : "White";

    if (board.isCheckmate(colour)) {
        out << "Checkmate! " << other << " wins!" << std::endl;
        state = (colour == 0) ? B_Win : W_Win;
    } else if(board.isStalemate(colour)) {
        out << "Stalemate!" << std::endl;
        state = DRAW;
    } else if(board.isInCheck(colour)) {
        out << player << " is in check." << std::endl;
    }
}

void Game::endGame() {
    if (colour == 0) {
        state = B_Win;
        out << "Black wins!" << std::endl;
    }  else {
        state = W_Win;
        out << "White wins!" << std::endl;
    }
}

int Game::level(int player) const {
    switch (players[player]) {
        case PlayerType::Computer1: return 1;
        case PlayerType::Computer2: return 2;
        case PlayerType::Computer3: return 3;
        case PlayerType::Computer4: return 4;
        case PlayerType::Human: return 0;
    }
    return 0;
}

bool Game::isComputerTurn() const {return level(colour) != 0; }

//picks the best move the computer can make depending on the level
bool Game::computerMove() {
    std::vector<Move> moves = board.getLegalMoves(colour);
    if (moves.empty()) return false; //returns false if there no moves to player

    int lvl = level(colour);

    // tries an opening move before using the normal algorithm
    Move openingMove;
    if (lvl == 4 && openingBook.getNextMove(playedMoves, openingMove)) {
        if (board.isLegalMove(openingMove, colour)) {
            return move(openingMove);
        }
    }

    int other = (colour == 0) ? 1: 0;

    //list of moves for the computer
    std::vector<Level2MoveEvaluation> level2;
    std::vector<MoveEvaluation> level3;
    for (const Move &m : moves) {
        Board after{board}; //copies board to test the moves on.
        after.movePiece(m, colour);
        //after move, do the normal checks and add them to the level lists
        bool check = after.isInCheck(other);
        bool safe = !after.isSquareAttacked(m.next, other);
        level2.push_back(Level2MoveEvaluation{m, check});
        level3.push_back(MoveEvaluation{m, safe, check});
    }

    Move chosen;
    //hands stuff over to the computer class to deal with and pick the move
    if (lvl == 1) chosen = chooseLevel1(moves);
    else if (lvl == 2) chosen = chooseLevel2(level2);
    else if (lvl == 3) chosen = chooseLevel3(level3);
    else chosen = chooseLevel4(board, colour);
    return move(chosen); //performs the move
}

void Game::setOpeningBookEnabled(bool enabled) {
    openingBook.setEnabled(enabled);
}

void Game::printHistory() const {
    if (playedMoves.empty()) {
        out << "No moves have been made yet." << std::endl;
        return;
    }

    out << "Move History:" << std::endl;

    for (std::size_t i = 0; i < playedMoves.size(); ++i) {
        const Move &m = playedMoves[i];

        out << i + 1 << ". "
            << m.prev.toString() << " -> "
            << m.next.toString();

        if (m.promotion != '\0') {
            out << " = " << m.promotion;
        }

        out << std::endl;
    }
}

int Game::getState() const { return state;}

int Game::getTurn() const {return colour;}
