#include "movehistory.h"
#include <utility>

// creates a node, which has a copy of the board and the current turn
MoveHistory::Node::Node(const Board &board, int turn,
                        std::unique_ptr<Node> next)
    : board{board}, turn{turn}, next{std::move(next)} {}

// saves the current board state
void MoveHistory::saveState(const Board &board, int turn) {
    head = std::make_unique<Node>(board, turn, std::move(head));
}

// restores the most recent savestate
bool MoveHistory::undoMove(Board &board, int &turn) {
    if (!head) {
        return false;
    }

    board = head->board;
    turn = head->turn;

    head = std::move(head->next);

    return true;
}

// checks if an undo is available
bool MoveHistory::canUndo() const {
    return head != nullptr;
}

// deletes all saved states
void MoveHistory::clear() {
    // removes nodes
    while (head) {
        head = std::move(head->next);
    }
}

// dtor
MoveHistory::~MoveHistory() {
    clear();
}
