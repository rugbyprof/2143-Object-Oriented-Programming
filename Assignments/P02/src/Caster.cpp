// Caster.cpp — YOU implement the functions marked TODO.

#include "Caster.h"

#include <utility>

Caster::Caster(std::string name, int level, Abilities abilities, int hitDie, Ability casting)
    : Hero(std::move(name), level, abilities, hitDie), casting_(casting) {
    // TODO: start with level + 1 spell slots
}

int Caster::slotsLeft() const { return slots_; }
int Caster::castingMod() const { return mod(casting_); }

int Caster::spellSaveDC() const {
    return 10;   // TODO
}

int Caster::spellAttackBonus() const {
    return 0;   // TODO
}

bool Caster::useSlot() {
    return true;   // TODO
}
