#pragma once

#include "Caster.h"

// -----------------------------------------------------------------------
// Cleric — armored healer.  (header provided; YOU write Cleric.cpp)
//
//   Hit die d8 · STR 14  DEX 10  CON 13  INT 10  WIS 16  CHA 12
//   Casting ability: WIS · Armor: chain mail and shield, AC 18
//
// ADDED COMPONENTS
//   armorClass()     18
//   mace()           Weapon: mace 1d6 bludgeoning (STR)
//   actions(), in this order:
//     1. "Mace at <name>" (priority 1) for each living enemy:
//        attack(battle, enemy, mace(), STR mod + proficiency, STR mod)
//     2. "Sacred Flame at <name>" (priority 1) for each living enemy:
//        saveAttack(battle, {enemy}, ...) 1d8 radiant (2d8 at level 5),
//        DEX save against spellSaveDC(), NO damage on a save.
//     3. "Cure Wounds on <name>" (priority 3) for each living ally
//        (myself included, team order) with hp <= maxHp / 2, only while a
//        slot is left: useSlot(), then heal 1d8 + WIS mod (healTarget).
//        Rolls: 1d8.
// -----------------------------------------------------------------------
class Cleric : public Caster {
public:
    Cleric(std::string name, int level);

    std::string kind() const override;
    int armorClass() const override;
    std::vector<Action> actions(Battle& battle) override;
    std::vector<std::string> portrait() const override;

private:
    Weapon mace() const;
    void cureWounds(Battle& battle, Character& ally);
};
