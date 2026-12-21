// Wyrmling.cpp — YOU implement the functions marked TODO.

#include "Wyrmling.h"

#include "Battle.h"
#include "Event.h"

#include <utility>

Wyrmling::Wyrmling(std::string name)
    : Monster(std::move(name), Abilities{19, 10, 17, 12, 11, 15}, 75, 17,
              Weapon{"bite", 1, 10, DamageType::Piercing, Ability::Str}, 6, 4) {}

std::string Wyrmling::kind() const { return "Wyrmling"; }

bool Wyrmling::breathReady() const { return breathReady_; }

void Wyrmling::startTurn(Battle& battle) {
    (void)battle;   // TODO: Recharge (see Wyrmling.h)
}

std::vector<Action> Wyrmling::actions(Battle& battle) {
    std::vector<Action> list = Monster::actions(battle);
    // TODO: add "Fire Breath" (priority 3) while the breath is ready
    return list;
}

void Wyrmling::fireBreath(Battle& battle) {
    (void)battle;   // TODO: use the breath on every living enemy
}

std::vector<std::string> Wyrmling::portrait() const {
    return {R"(   /\_/\  ~ )",
            R"(  ( o.o )~~ )",
            R"(  />\^/<\   )",
            R"( /( ||| )\  )",
            R"(   ^^ ^^    )"};
}
