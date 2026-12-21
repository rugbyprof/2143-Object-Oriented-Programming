#pragma once

#include <ostream>
#include <string>

// -----------------------------------------------------------------------
// Command-line options and the game setup.  (provided)
//
//   ./build/battle teams/demo.txt                 AI vs AI, plain log, random seed
//   ./build/battle teams/demo.txt --seed 7        the same battle every time
//   ./build/battle teams/demo.txt --animate       watch it in the arena view
//   ./build/battle teams/demo.txt --play          you control the first team
//   ./build/battle teams/demo.txt --play --hotseat   two players, one keyboard
//   ./build/battle --test                         run the unit tests
// -----------------------------------------------------------------------
struct Options {
    std::string teamFile;
    unsigned seed = 0;
    bool seedGiven = false;
    int rounds = 20;
    bool animate = false;
    int speedMs = 800;
    bool play = false;
    bool hotseat = false;
    bool runTests = false;
};

// Parses argv. On an error: prints it with the usage and exits(1).
Options parseOptions(int argc, char* argv[]);

// Loads the teams, prints "Seed: N", and runs the battle with the view the
// options ask for. Returns the winner's name (or "draw").
std::string playGame(const Options& options, std::ostream& out);
