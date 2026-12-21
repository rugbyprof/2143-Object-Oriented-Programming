// Rogue.cpp — YOU implement the functions marked TODO.

#include "Rogue.h"

#include "Battle.h"

#include <utility>

Rogue::Rogue(std::string name, int level)
    : Martial(std::move(name), level, Abilities{10, 16, 14, 12, 12, 10}, 8,
              Weapon{"shortsword", 1, 6, DamageType::Piercing, Ability::Dex}) {}

std::string Rogue::kind() const { return "Rogue"; }

int Rogue::armorClass() const {
    return 10;   // TODO: leather armor
}

int Rogue::extraD6(const Battle& battle) const {
    (void)battle;
    return 0;   // TODO: Sneak Attack
}

std::vector<std::string> Rogue::portrait() const {
    return {R"(    .--.    )",
            R"(   (-_-)  / )",
            R"(  /|\ /|\/  )",
            R"(   |   |    )",
            R"(   /   \    )"};
}
