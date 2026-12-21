// Barbarian.cpp — YOU implement the functions marked TODO. (Fighter.cpp is the model.)

#include "Barbarian.h"

#include "Battle.h"

#include <utility>

Barbarian::Barbarian(std::string name, int level)
    : Martial(std::move(name), level, Abilities{16, 13, 14, 8, 12, 10}, 12,
              Weapon{"greataxe", 1, 12, DamageType::Slashing, Ability::Str}) {}

std::string Barbarian::kind() const { return "Barbarian"; }

bool Barbarian::isRaging() const { return raging_; }

int Barbarian::armorClass() const {
    return 10;   // TODO: Unarmored Defense
}

int Barbarian::damageBonus() const {
    return Martial::damageBonus();   // TODO: +2 while raging
}

void Barbarian::takeDamage(int amount, DamageType type) {
    // TODO: halve physical damage while raging, then call the base version
    Character::takeDamage(amount, type);
}

std::vector<Action> Barbarian::actions(Battle& battle) {
    std::vector<Action> list = Martial::actions(battle);
    // TODO: add "Rage" (priority 5) while not raging
    return list;
}

void Barbarian::rage(Battle& battle) {
    (void)battle;   // TODO: start raging and announce "Rage"
}

std::vector<std::string> Barbarian::portrait() const {
    return {R"(    ___  ][ )",
            R"(   (>o<) || )",
            R"(  /|###|=|| )",
            R"(   |###|    )",
            R"(   /   \    )"};
}
