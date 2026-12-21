// Fighter.cpp — provided: a complete example. Read it before writing the others.

#include "Fighter.h"

#include "Battle.h"

#include <utility>

Fighter::Fighter(std::string name, int level)
    : Martial(std::move(name), level, Abilities{16, 12, 15, 10, 11, 8}, 10,
              Weapon{"longsword", 1, 8, DamageType::Slashing, Ability::Str}) {}

std::string Fighter::kind() const { return "Fighter"; }

int Fighter::armorClass() const { return 16; }

std::vector<Action> Fighter::actions(Battle& battle) {
    // EXTEND the base version instead of replacing it: start with
    // Martial's attack actions, then add what only a Fighter can do.
    std::vector<Action> list = Martial::actions(battle);
    if (!secondWindUsed_ && hp() <= maxHp() / 2) {
        list.push_back({"Second Wind (heal 1d10 + " + std::to_string(level()) + ")", 4,
                        [this](Battle& b) { secondWind(b); }});
    }
    return list;
}

void Fighter::secondWind(Battle& battle) {
    secondWindUsed_ = true;
    healTarget(battle, *this, "Second Wind", battle.dice().roll(1, 10) + level());
}

std::vector<std::string> Fighter::portrait() const {
    return {R"(    ,^.     )",
            R"(   (o o)  | )",
            R"(  /|=#=|\-+-)",
            R"(   |=#=|  | )",
            R"(   _/ \_    )"};
}
