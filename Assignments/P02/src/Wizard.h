#pragma once

#include "Caster.h"

// -----------------------------------------------------------------------
// Wizard — fragile, but brings fire.  (header provided; YOU write Wizard.cpp)
//
//   Hit die d6 · STR 8  DEX 14  CON 13  INT 16  WIS 12  CHA 10
//   Casting ability: INT · No armor
//
// ADDED COMPONENTS
//   armorClass()     10 + DEX mod
//   fireBolt()       the Fire Bolt "weapon": 1d10 fire (2d10 at level 5),
//                    attack bonus = spellAttackBonus(), damage bonus 0
//   actions(), in this order:
//     1. "Fire Bolt at <name>" (priority 1) for each living enemy:
//        attack(battle, enemy, fireBolt(), spellAttackBonus(), 0)
//        Rolls: d20; if hit, the damage dice.
//     2. "Burning Hands (<n> slots left)" (priority 2), only while a slot is
//        left AND at least 2 enemies are alive: useSlot(), then
//        saveAttack on the FIRST 3 living enemies (or fewer):
//        3d6 fire, DEX save against spellSaveDC(), half on a save.
//        Rolls: 3d6 once, then each target's d20.
// -----------------------------------------------------------------------
class Wizard : public Caster {
public:
    Wizard(std::string name, int level);

    std::string kind() const override;
    int armorClass() const override;
    std::vector<Action> actions(Battle& battle) override;
    std::vector<std::string> portrait() const override;

private:
    Weapon fireBolt() const;
    void burningHands(Battle& battle);
};
