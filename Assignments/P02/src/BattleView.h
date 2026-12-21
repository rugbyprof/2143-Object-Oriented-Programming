#pragma once

#include "Event.h"

class Battle;

// -----------------------------------------------------------------------
// BattleView — anything that wants to hear what happens in a battle.
// (provided)
//
// Battle never prints. It reports each Event to its view:
//   LogView    one plain line per event: the GRADED output (the default)
//   ArenaView  an FTXUI picture of attacker vs. target  (--animate, --play)
// Swapping views can't change the battle, only how you watch it. A class
// that reports events to "whoever is listening" is the OBSERVER pattern.
// -----------------------------------------------------------------------
class BattleView {
public:
    virtual ~BattleView() = default;
    virtual void show(const Event& event, const Battle& battle) = 0;
};
