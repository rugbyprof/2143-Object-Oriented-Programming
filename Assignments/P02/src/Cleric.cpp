// Cleric.cpp — YOU implement the functions marked TODO.

#include "Cleric.h"

#include "Battle.h"

#include <utility>

Cleric::Cleric(std::string name, int level)
    : Caster(std::move(name), level, Abilities{14, 10, 13, 10, 16, 12}, 8, Ability::Wis) {}

std::string Cleric::kind() const { return "Cleric"; }

Weapon Cleric::mace() const {
    return Weapon{"mace", 1, 6, DamageType::Bludgeoning, Ability::Str};
}

int Cleric::armorClass() const {
    return 10;   // TODO
}

std::vector<Action> Cleric::actions(Battle& battle) {
    std::vector<Action> list;
    (void)battle;   // TODO: maces, then Sacred Flames, then Cure Wounds (see Cleric.h)
    return list;
}

void Cleric::cureWounds(Battle& battle, Character& ally) {
    (void)battle;   // TODO: spend a slot; heal 1d8 + WIS mod
    (void)ally;
}

std::vector<std::string> Cleric::portrait() const {
    return {R"(    .-+-.   )",
            R"(   ( o o) ++)",
            R"(  /|  +  |\ )",
            R"(   | ___ |  )",
            R"(   /_   _\  )"};
}
