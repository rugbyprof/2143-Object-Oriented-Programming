#pragma once

#include "Monster.h"

// -----------------------------------------------------------------------
// Wyrmling — a young red dragon. Small for a dragon; enormous for you.
// (header provided; YOU write the TODOs in Wyrmling.cpp)
//
//   Stat block: AC 17 · HP 75 · STR 19  DEX 10  CON 17  INT 12  WIS 11  CHA 15
//   Bite: +6 to hit, 1d10 + 4 piercing
//
// ADDED COMPONENTS
//   breathReady_   true at the start of the battle
//   startTurn()    RECHARGE: if the breath is NOT ready, roll a d6; on a 5
//                  or 6 it's ready again. Report a Recharge event (what =
//                  "Fire Breath", roll = the d6, success = ready).
//                  If the breath is already ready: no roll, no event.
//                  Rolls: d6 (only when not ready).
//   actions()      Monster's bites, PLUS "Fire Breath" (priority 3) while
//                  ready: breathReady_ = false, then saveAttack on EVERY
//                  living enemy: 7d6 fire, DEX save against DC 13, half on
//                  a save.        Rolls: 7d6 once, then each target's d20.
// -----------------------------------------------------------------------
class Wyrmling : public Monster {
public:
    explicit Wyrmling(std::string name);

    std::string kind() const override;
    void startTurn(Battle& battle) override;
    std::vector<Action> actions(Battle& battle) override;
    std::vector<std::string> portrait() const override;

    bool breathReady() const;

private:
    bool breathReady_ = true;
    void fireBreath(Battle& battle);
};
