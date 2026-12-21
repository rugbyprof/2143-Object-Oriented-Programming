#pragma once

#include "BattleView.h"

#include <chrono>
#include <iostream>

// -----------------------------------------------------------------------
// ArenaView — draws each event as a small picture with FTXUI: the
// attacker and the target side by side, with portraits, HP bars, and what
// happened.  (provided: you don't need to change it)
//
//   ./build/battle teams/demo.txt --animate          watch the AI fight
//   ./build/battle teams/demo.txt --animate --speed 300
//
// Each frame clears the terminal, draws, and pauses. It's a view only:
// the battle, and the dice, are exactly the same as with LogView.
// -----------------------------------------------------------------------
class ArenaView : public BattleView {
public:
    explicit ArenaView(std::chrono::milliseconds delay, std::ostream& out = std::cout);
    void show(const Event& event, const Battle& battle) override;

private:
    std::chrono::milliseconds delay_;
    std::ostream& out_;
};
