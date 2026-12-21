#pragma once

#include "Martial.h"

// -----------------------------------------------------------------------
// Fighter — armor, a longsword, and grit.  (provided: a COMPLETE example)
//
//   Hit die d10 · STR 16  DEX 12  CON 15  INT 10  WIS 11  CHA 8
//   Weapon: longsword 1d8 slashing (STR) · Armor: chain mail, AC 16
//
// ADDED COMPONENTS
//   secondWindUsed_  Second Wind works once per battle
//   armorClass()     16
//   actions()        Martial's attacks, PLUS "Second Wind" (priority 4)
//                    while it's unused and hp <= maxHp / 2:
//                    heal 1d10 + level.        Rolls: 1d10.
// -----------------------------------------------------------------------
class Fighter : public Martial {
public:
    Fighter(std::string name, int level);

    std::string kind() const override;
    int armorClass() const override;
    std::vector<Action> actions(Battle& battle) override;
    std::vector<std::string> portrait() const override;

private:
    bool secondWindUsed_ = false;
    void secondWind(Battle& battle);
};
