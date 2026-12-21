// Hero.cpp — YOU implement the functions marked TODO.

#include "Hero.h"

#include <stdexcept>
#include <utility>

Hero::Hero(std::string name, int level, Abilities abilities, int hitDie)
    : Character(std::move(name), level, abilities), hitDie_(hitDie) {
    // TODO: validate the level, then setMaxHp(...) with the HP formula
    setMaxHp(hitDie);
}

int Hero::hitDie() const { return hitDie_; }

int Hero::proficiency() const {
    return 2;   // TODO: 2 + (level - 1) / 4
}
