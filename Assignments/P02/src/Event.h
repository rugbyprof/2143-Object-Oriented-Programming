#pragma once

#include "Weapon.h"   // DamageType

#include <string>
#include <vector>

class Character;

// -----------------------------------------------------------------------
// Event — one thing that happened, reported to Battle::report(), which
// passes it to the view (LogView prints a line; ArenaView draws a frame).
// (provided)
//
// Character code fills in the numbers. It never formats text: LogView
// does that, so every log uses exactly the same format.
// -----------------------------------------------------------------------
enum class EventKind {
    Start,       // what = "A vs B"
    Initiative,  // what = "Lyra 21, Snik 17, ..."
    Round,       // amount = round number
    Attack,      // actor attacks target: roll, total, against (AC), success (hit), critical, amount, type, hp
    Save,        // target saves against actor's effect: roll, total, against (DC), success (saved), amount, type, hp
    Heal,        // actor heals target: amount (hp actually restored), hp
    Ability,     // actor uses what (Rage, ...)
    Recharge,    // actor rolls to recharge what: roll, success (ready)
    Fall,        // target drops to 0 hp
    Victory,     // what = winning team, amount = rounds
    Draw         // amount = rounds
};

struct Event {
    EventKind kind = EventKind::Ability;
    const Character* actor = nullptr;
    const Character* target = nullptr;
    std::string what;            // weapon, spell, or ability name

    int roll = 0;                // the d20 (or recharge d6)
    int total = 0;               // roll + bonus
    int against = 0;             // the target's AC, or the DC
    bool success = false;        // hit / saved / ready
    bool critical = false;

    int amount = 0;              // damage rolled, or healing done
    DamageType type = DamageType::Slashing;
    int hpBefore = 0;
    int hpAfter = 0;

    std::vector<std::string> rolls;   // filled in by Battle::report
};
