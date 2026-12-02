#include "openings.h"
#include <cstdlib>
#include <string>

// helper to make a move with chess notation
Move makeOpeningMove(const std::string &from, const std::string &to) {
    return Move{
        Position::convert(from),
        Position::convert(to)
    };
}

// init opening book with three default openings
Openings::Openings() {

    // ruy Lopez opening
    addOpening({
        makeOpeningMove("e2", "e4"),
        makeOpeningMove("e7", "e5"),
        makeOpeningMove("g1", "f3"),
        makeOpeningMove("b8", "c6"),
        makeOpeningMove("f1", "b5"),
        makeOpeningMove("a7", "a6"),
        makeOpeningMove("b5", "a4"),
        makeOpeningMove("g8", "f6"),
        makeOpeningMove("e1", "g1"),
        makeOpeningMove("f8", "e7"),
        makeOpeningMove("f1", "e1"),
        makeOpeningMove("b7", "b5"),
        makeOpeningMove("a4", "b3"),
        makeOpeningMove("d7", "d6"),
        makeOpeningMove("c2", "c3"),
        makeOpeningMove("e8", "g8"),
        makeOpeningMove("h2", "h3"),
        makeOpeningMove("c6", "a5"),
        makeOpeningMove("b3", "c2"),
        makeOpeningMove("c7", "c5"),
        makeOpeningMove("d2", "d4"),
        makeOpeningMove("d8", "c7"),
        makeOpeningMove("b1", "d2"),
        makeOpeningMove("c8", "d7")
    });

    // italian game
    addOpening({
        makeOpeningMove("e2", "e4"),
        makeOpeningMove("e7", "e5"),
        makeOpeningMove("g1", "f3"),
        makeOpeningMove("b8", "c6"),
        makeOpeningMove("f1", "c4"),
        makeOpeningMove("f8", "c5"),
        makeOpeningMove("c2", "c3"),
        makeOpeningMove("g8", "f6"),
        makeOpeningMove("d2", "d3"),
        makeOpeningMove("d7", "d6"),
        makeOpeningMove("e1", "g1"),
        makeOpeningMove("e8", "g8"),
        makeOpeningMove("f1", "e1"),
        makeOpeningMove("a7", "a6"),
        makeOpeningMove("c4", "b3"),
        makeOpeningMove("c5", "a7"),
        makeOpeningMove("h2", "h3"),
        makeOpeningMove("h7", "h6"),
        makeOpeningMove("b1", "d2"),
        makeOpeningMove("f8", "e8"),
        makeOpeningMove("d2", "f1"),
        makeOpeningMove("c8", "e6"),
        makeOpeningMove("f1", "g3"),
        makeOpeningMove("d8", "d7")
    });

    // queens gambit
    addOpening({
        makeOpeningMove("d2", "d4"),
        makeOpeningMove("d7", "d5"),
        makeOpeningMove("c2", "c4"),
        makeOpeningMove("e7", "e6"),
        makeOpeningMove("b1", "c3"),
        makeOpeningMove("g8", "f6"),
        makeOpeningMove("c1", "g5"),
        makeOpeningMove("f8", "e7"),
        makeOpeningMove("e2", "e3"),
        makeOpeningMove("e8", "g8"),
        makeOpeningMove("g1", "f3"),
        makeOpeningMove("h7", "h6"),
        makeOpeningMove("g5", "h4"),
        makeOpeningMove("b7", "b6"),
        makeOpeningMove("c4", "d5"),
        makeOpeningMove("e6", "d5"),
        makeOpeningMove("f1", "d3"),
        makeOpeningMove("c8", "b7"),
        makeOpeningMove("e1", "g1"),
        makeOpeningMove("b8", "d7"),
        makeOpeningMove("a1", "c1"),
        makeOpeningMove("c7", "c5"),
        makeOpeningMove("d4", "c5"),
        makeOpeningMove("d7", "c5")
    });
}

// adds an opening
void Openings::addOpening(const std::vector<Move> &sequence) {
    if (!sequence.empty()) {
        openings.push_back(sequence);
    }
}

// enables or disables the opening book
void Openings::setEnabled(bool enabled) {
    this->enabled = enabled;
}

// checks whether the opening book is enabled
bool Openings::isEnabled() const {
    return enabled;
}

// get next move if applicable
bool Openings::getNextMove(const std::vector<Move> &gameHistory,
                           Move &nextMove) const {

    // opening book is disabled
    if (!enabled) {
        return false;
    }

    std::vector<Move> possibleMoves;

    // see if game history matches an opening
    for (const std::vector<Move> &opening : openings) {

        // amount of moves played cannot exceed the opening len
        if (opening.size() > gameHistory.size()) {

            bool matches = true;

            // compare the moves already played with the opening
            for (std::size_t i = 0; i < gameHistory.size(); ++i) {

                const Move &played = gameHistory[i];
                const Move &stored = opening[i];

                if (played.prev.row != stored.prev.row ||
                    played.prev.col != stored.prev.col ||
                    played.next.row != stored.next.row ||
                    played.next.col != stored.next.col ||
                    played.promotion != stored.promotion) {

                    matches = false;
                }
            }

            // if the history matches, go to the next move
            if (matches) {
                possibleMoves.push_back(opening[gameHistory.size()]);
            }
        }
    }

    // no matching opening found
    if (possibleMoves.empty()) {
        return false;
    }

    // randomly choose the next move for all matching openings
    int index = rand() % static_cast<int>(possibleMoves.size());

    nextMove = possibleMoves[index];

    return true;
}
