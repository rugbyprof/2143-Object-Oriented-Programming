#pragma once

#include "Martial.h"

// -----------------------------------------------------------------------
// Barbarian — fights with fury.  (header provided; YOU write Barbarian.cpp)
//
//   Hit die d12 · STR 16  DEX 13  CON 14  INT 8  WIS 12  CHA 10
//   Weapon: greataxe 1d12 slashing (STR) · No armor
//
// ADDED COMPONENTS
//   raging_          false until the Barbarian rages; then true for the rest of the battle
//   armorClass()     Unarmored Defense: 10 + DEX mod + CON mod
//   damageBonus()    Martial's damage bonus, +2 while raging
//   takeDamage()     while raging: RESISTANCE to physical damage (slashing,
//                    piercing, bludgeoning): take half, rounded down. Then
//                    call Character::takeDamage with the new amount.
//   actions()        Martial's attacks, PLUS "Rage" (priority 5) while not
//                    raging: set raging_, announce "Rage".     Rolls: none.
// -----------------------------------------------------------------------
class Barbarian : public Martial {
public:
    Barbarian(std::string name, int level);

    std::string kind() const override;
    int armorClass() const override;
    void takeDamage(int amount, DamageType type) override;
    std::vector<Action> actions(Battle& battle) override;
    std::vector<std::string> portrait() const override;

    bool isRaging() const;

protected:
    int damageBonus() const override;

private:
    bool raging_ = false;
    void rage(Battle& battle);
};
