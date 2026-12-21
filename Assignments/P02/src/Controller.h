#pragma once

#include "Action.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Battle;
class Character;

// -----------------------------------------------------------------------
// Controller — WHO decides what a character does.  (provided)
//
// A character knows what it CAN do (actions()). A Controller picks one.
// Each Team has a Controller, so the same battle code runs:
//   AI vs AI          grading, demos
//   you vs AI         --play
//   you vs a friend   --play --hotseat   (one keyboard, taking turns)
//
// A future RemoteController (over a network) would plug in right here,
// without changing Battle or any character.
// -----------------------------------------------------------------------
class Controller {
public:
    virtual ~Controller() = default;

    // Returns the index of the chosen action. 'actions' is never empty.
    virtual size_t choose(Character& actor, const std::vector<Action>& actions,
                          Battle& battle) = 0;
};

// Picks the action with the highest priority. If several share the
// highest priority, it rolls a die to pick one of them:
//   d<number tied>, and the roll picks among the tied actions in list order.
// If exactly one action has the highest priority, it rolls nothing.
class AIController : public Controller {
public:
    size_t choose(Character& actor, const std::vector<Action>& actions, Battle& battle) override;
};

// Shows the actions as a numbered menu and reads a number.
class HumanController : public Controller {
public:
    explicit HumanController(std::string player, std::istream& in = std::cin,
                             std::ostream& out = std::cout);
    size_t choose(Character& actor, const std::vector<Action>& actions, Battle& battle) override;

private:
    std::string player_;
    std::istream& in_;
    std::ostream& out_;
};

// For tests: returns the given indexes, in order.
class ScriptedController : public Controller {
public:
    explicit ScriptedController(std::vector<size_t> picks);
    size_t choose(Character& actor, const std::vector<Action>& actions, Battle& battle) override;

private:
    std::vector<size_t> picks_;
    size_t next_ = 0;
};
