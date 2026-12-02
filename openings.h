#ifndef OPENINGS_H
#define OPENINGS_H

#include <vector>
#include "move.h"

class Openings {
    // stores all of the openings
    std::vector<std::vector<Move>> openings;
    bool enabled = true;
public:
    Openings();

    // adds a new opening
    void addOpening(const std::vector<Move> &sequence);

    // gets the next move from an opening
    bool getNextMove(const std::vector<Move> &gameHistory,
                     Move &nextMove) const;
    // enables or disables the usage of openings
    void setEnabled(bool enabled);

    // checks if using openings is enabled or not
    bool isEnabled() const;
};

#endif
