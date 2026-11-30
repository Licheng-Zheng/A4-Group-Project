#include <iostream>
#include <cstdlib>
#include <ctime>
#include "commandinterpreter.h"

int main() {
    std::srand(std::time(nullptr)); // program wasnt properly using random

    Commandinterpreter c;
    c.start(std::cin, std::cout);
}
