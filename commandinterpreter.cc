#include <ostream>
#include <sstream>
#include "commandinterpreter.h"
#include <memory>
#include "king.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "pawn.h"

PlayerType parsePlayerType(const std::string &player) {
    if (player == "computer1") return PlayerType::Computer1;
    if (player == "computer2") return PlayerType::Computer2;
    if (player == "computer3") return PlayerType::Computer3;
    if (player == "computer4") return PlayerType::Computer4;
    return PlayerType::Human;
}

Commandinterpreter::Commandinterpreter() : game{nullptr}, whiteScore{0}, blackScore{0}, startTurn(0), customSetup{false} { startBoard.initDefaultBoard(); }

Commandinterpreter::~Commandinterpreter() {}

//used in setup to create pieces
std::unique_ptr<Piece> createPiece(char c, Position p) {
    int colour = (c >= 'a' && c <= 'z') ? 1:0;
    //switches black to uppercase otherwise its already uppercased
    char uppercase = (colour == 1) ? c - 'a' + 'A' : c;
    if (uppercase == 'K') return std::make_unique<King>(colour, p);
    if (uppercase == 'Q') return std::make_unique<Queen>(colour, p);
    if (uppercase == 'R') return std::make_unique<Rook>(colour, p);
    if (uppercase == 'B') return std::make_unique<Bishop>(colour, p);
    if (uppercase == 'N') return std::make_unique<Knight>(colour, p);
    if (uppercase == 'P') return std::make_unique<Pawn>(colour, p);
    return nullptr;
}

void Commandinterpreter::start(std::istream &in, std::ostream &out) {
    std::string s;
    while (std::getline(in,s)) {
        std::istringstream args{s};
        std::string command;
        if (!(args >> command)) continue; //checks for empty lines - goes to next iteration if empty

        //checks the command and runs the approiate functions
        if (command == "game") {
    	    beginGame(args, out);
	} else if (command == "move") {
    	    makeMove(args, out);
	} else if (command == "undo") {
    	    if (!game) {
        	out << "No game is running" << std::endl;
    	    } else if (!game->undoMove()) {
                out << "No moves to undo" << std::endl;
    	    }
        } else if (command == "book") {
            std::string setting;

            if (!game) {
                out << "No game is running" << std::endl;
            } else if (!(args >> setting)) {
                out << "Please use: book (on or off)" << std::endl;
            } else if (setting == "on") {
                game->setOpeningBookEnabled(true);
                out << "Opening book enabled" << std::endl;
            } else if (setting == "off") {
                game->setOpeningBookEnabled(false);
                out << "Opening book disabled" << std::endl;
            } else {
                out << "Please use: book (on or off)" << std::endl;
            }
        } else if (command == "history") {
            if (!game) {
                out << "No game is running" << std::endl;
            } else {
                game->printHistory();
            }
        } else if (command == "resign") {
            if (!game) {
                out << "No game is running" << std::endl;
            } else {
                game->endGame();
                checkEnd();
            }
        } else if (command == "setup") {
            if (game) out << "Can't use setup while a game is running" << std::endl;
            else setup(in, out);
        } else {
            out << "Invalid command: " << command << std::endl;
        }
    }
    printScore(out);
}

void Commandinterpreter::beginGame(std::istream &args, std::ostream &out) {
    if (game) {
        out << "A game is already running" << std::endl;
        return;
    }
    std::string white, black;
    if (!(args >> white >> black) || !isValid(white) || !isValid(black)) {
        out << "Please use: game (human or computer1-4) (human or computer1-4)" << std::endl;
        return;
    }
    PlayerType whiteType = parsePlayerType(white);
    PlayerType blackType = parsePlayerType(black);
    bool useOpeningBook = !customSetup && startTurn == 0;

    game = std::make_unique<Game>(whiteType, blackType, startBoard, startTurn, out, useOpeningBook);
    startBoard.initDefaultBoard();
    startTurn = 0;
    customSetup = false;
    checkEnd();
}

void Commandinterpreter::makeMove(std::istream &args, std::ostream &out) {
    if (!game) {
        out << "No game is running" << std::endl;
        return;
    }
    std::string prev;
    
    //deals with "move" - usually used if the user mistypes or its the computers turn
    if (!(args >> prev)) {
        if (!game->isComputerTurn()) {
            out << "Human's turn" << std::endl;
            return;
        }
        //checks if the computer can even play
        if (!game->computerMove()) out << "No legal moves for the computer" << std::endl;
        checkEnd();
        return;
    }

    //if player tries to move when its the computer's turn
    if (game->isComputerTurn()) {
        out << "It's the computer's turn, please type move" << std::endl;
        return;
    }

    //copies user's input into a position then set move m
    std::string next;
    args >> next;
    Move m;
    m.prev = Position::convert(prev);
    m.next = Position::convert(next);
    if (!m.prev.isValid() || !m.next.isValid()) {
        out << "Invalid position" << std::endl;
        return;
    }

    //check for promotion
    std::string promo;
    if (args >> promo) {
        char p = promo[0];
        if (promo.length() != 1 || !(p == 'Q' || p == 'R' || p == 'B' || p == 'N' || p == 'q' || p == 'r' || p == 'b' || p == 'n')) {
            out << "Not a valid promotion type" << std::endl;
            return;
        }
        m.promotion = promo[0];
    }
    if (!game -> move(m)) out << "Illegal move" << std::endl;
    checkEnd();
}

void Commandinterpreter::setup(std::istream &in, std::ostream &out) {
    out << "Starting setup mode" << std::endl;
    std::string s;
    while (std::getline(in, s)) {
        std::istringstream args{s};
        std::string command;
        if (!(args >> command)) continue;
        //Bunch of setup command checkings
        if (command == "+") {
            std::string piece, square;
            args >> piece >> square;
            Position p = Position::convert(square);
            char c = (piece.length() == 1) ? piece[0] : ' ';
            if (!(c == 'Q' || c == 'R' || c == 'B' || c == 'N' || c == 'K' || c == 'P' || c == 'k' || c == 'p' || c == 'q' || c == 'r' || c == 'b' || c == 'n') || !p.isValid()) {
                out << "Invalid Input - Please use: + (piece) (square)" << std::endl;
                continue;
            }
            startBoard.placePiece(createPiece(c,p), p);
	    customSetup = true;
            out << startBoard;
        } else if (command == "-") {
            std::string square;
            args >> square;
            Position p = Position::convert(square);
            if (!p.isValid()) {
                out << "Invalid input - Please use: - (square)" << std::endl;
                continue;
            }
            if (!startBoard.getPieceAt(p)) continue; //check if theres a piece there
            startBoard.removePiece(p);
	    customSetup = true;
            out << startBoard;
        } else if (command == "=") {
            std::string colour;
            args >> colour;
            if (colour != "white" && colour != "black") {
                out << "Invalid input - Please use: = (white or black)" << std::endl;
                continue;
            }
            startTurn = (colour == "white") ? 0 : 1;
        } else if (command == "done") {
            //checks for a valid setup board
            if (!startBoard.isValidSetup()) {
                out << "Setup Invalid - please have only 1 king each, no pawns on row 1 or 8 and no king in check" << std::endl;
                continue;
            }
        out << "Ending setup mode" << std::endl;
        return;
        } else {
        out << "Invalid setup command: " << command << std::endl;
        }
    }
}


void Commandinterpreter::checkEnd() {
    if (!game) return;
    int state = game->getState();
    if (state == PLAYING) return;
    if (state == W_Win) whiteScore += 1;
    else if (state == B_Win) blackScore += 1;
    else if (state == DRAW) {
        whiteScore += 0.5;
        blackScore += 0.5;
    }
    game = nullptr;
}

bool Commandinterpreter::isValid(const std::string &p) const { return p == "human" || p == "computer1" || p == "computer2" || p == "computer3" || p == "computer4"; }

void Commandinterpreter::printScore(std::ostream &out) const {
    out << "Final Score:" << std::endl;
    out << "White: " << whiteScore << std::endl;
    out << "Black: " << blackScore << std::endl;
}
