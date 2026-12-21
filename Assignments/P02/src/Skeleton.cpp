// Skeleton.cpp — YOU implement the functions marked TODO.

#include "Skeleton.h"

#include <utility>

Skeleton::Skeleton(std::string name)
    : Monster(std::move(name), Abilities{10, 14, 15, 6, 8, 5}, 13, 13,
              Weapon{"shortsword", 1, 6, DamageType::Piercing, Ability::Dex}, 4, 2) {}

std::string Skeleton::kind() const { return "Skeleton"; }

void Skeleton::takeDamage(int amount, DamageType type) {
    // TODO: double bludgeoning damage, then call the base version
    Character::takeDamage(amount, type);
}

std::vector<std::string> Skeleton::portrait() const {
    return {R"(     .-.    )",
            R"(    (x x)   )",
            R"(   --|=|--  )",
            R"(    /|-|\   )",
            R"(     / \    )"};
}
