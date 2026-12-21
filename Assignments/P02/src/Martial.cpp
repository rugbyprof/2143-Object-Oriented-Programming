// Martial.cpp — YOU implement the functions marked TODO.

#include "Martial.h"

#include "Battle.h"

#include <utility>

Martial::Martial(std::string name, int level, Abilities abilities, int hitDie, Weapon weapon)
    : Hero(std::move(name), level, abilities, hitDie), weapon_(std::move(weapon)) {}

const Weapon& Martial::weapon() const { return weapon_; }

int Martial::extraD6(const Battle&) const { return 0; }

int Martial::attackBonus() const {
    return 0;   // TODO
}

int Martial::damageBonus() const {
    return 0;   // TODO
}

void Martial::weaponAttack(Battle& battle, Character& target) {
    (void)battle;   // TODO
    (void)target;
}

std::vector<Action> Martial::actions(Battle& battle) {
    std::vector<Action> list;
    (void)battle;   // TODO: one attack Action per living enemy
    return list;
}
