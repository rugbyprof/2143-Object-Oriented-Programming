// main.cpp — Party Battle.  (provided, do not modify)

#include "Console.h"
#include "Game.h"
#include "Tests.h"

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    Options options = parseOptions(argc, argv);
    if (options.runTests)
        return runAllTests() ? 0 : 1;

    try {
        playGame(options, std::cout);
    } catch (const std::exception& e) {
        printError(e.what());
        return 1;
    }
    return 0;
}
