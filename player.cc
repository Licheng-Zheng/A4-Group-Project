#include "player.h"
#include "piece.h"

// init player colour
Player::Player(int colour): colour{colour} {}

// getter for colour
int Player::getColour() const {
    return colour;
}

Piece::Piece(int colour, Position pos) : colour{colour}, pos{pos} {}
int Piece::getColour() const {return colour;} 
Position Piece::getPosition() const {return pos;}
void Piece::setPosition(Position p) { pos = p;}
bool Piece::getHasMoved() const {return hasMoved;}
void Piece::setHasMoved(bool moved) { hasMoved = moved;}

