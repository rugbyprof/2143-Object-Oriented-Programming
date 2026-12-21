#pragma once

#include "Hero.h"

// -----------------------------------------------------------------------
// Caster — a Hero who casts spells.  (header provided; abstract)
//
// ADDED COMPONENTS
//   casting_            which ability powers the spells (INT for a Wizard, WIS for a Cleric)
//   slots_              spell slots left; the battle starts with level + 1
//   spellSaveDC()       8 + proficiency + casting mod: what targets must roll to resist
//   spellAttackBonus()  proficiency + casting mod: added to a spell's attack roll
//   useSlot()           spend one slot
// -----------------------------------------------------------------------
class Caster : public Hero {
public:
    int spellSaveDC() const;         // YOU
    int spellAttackBonus() const;    // YOU
    int slotsLeft() const;

protected:
    // YOU: slots_ starts at level + 1
    Caster(std::string name, int level, Abilities abilities, int hitDie, Ability casting);

    int castingMod() const;          // mod(casting_)

    // YOU: if a slot is left, spend it and return true; otherwise false.
    bool useSlot();

private:
    Ability casting_;
    int slots_ = 0;
};
