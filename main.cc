#include <iostream>
#include <cstdlib>
#include <random>
#include "commandinterpreter.h"

int main() {
    std::srand(std::random_device{}()); // seed random moves at startup

    Commandinterpreter c;
    c.start(std::cin, std::cout);
}
