#ifndef MOVEHISTORY_H
#define MOVEHISTORY_H

#include <memory>
#include "board.h"

class MoveHistory {
    // node stores a previous board state and whose turn it was
    struct Node {
        Board board;
        int turn;
        std::unique_ptr<Node> next;

        Node(const Board &board, int turn, std::unique_ptr<Node> next);
    };

    // points to the most recently saved state
    std::unique_ptr<Node> head;

public:
    // saves the current board state
    void saveState(const Board &board, int turn);

    // restores the latest savestate
    bool undoMove(Board &board, int &turn);

    // checks if an undo is available
    bool canUndo() const;

    // deletes all savestates
    void clear();

    ~MoveHistory();
};

#endif
