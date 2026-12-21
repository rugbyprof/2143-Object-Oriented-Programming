#pragma once

#include "Martial.h"

// -----------------------------------------------------------------------
// Rogue — quick, quiet, and deadly when a friend is near.
// (header provided; YOU write Rogue.cpp)
//
//   Hit die d8 · STR 10  DEX 16  CON 14  INT 12  WIS 12  CHA 10
//   Weapon: shortsword 1d6 piercing (DEX) · Armor: leather
//
// ADDED COMPONENTS
//   armorClass()     leather armor: 11 + DEX mod
//   extraD6()        SNEAK ATTACK: (level + 1) / 2 extra d6 on a hit, as
//                    long as at least one ally besides the Rogue is still
//                    alive. Otherwise 0.
//                    (battle.alliesOf(*this) includes the Rogue itself.)
//   actions()        Martial's attacks, unchanged (no override needed)
//   Rolls for an attack: d20; if hit, 1d6 (2d6 on a crit), then the
//   Sneak Attack d6s (doubled on a crit).
// -----------------------------------------------------------------------
class Rogue : public Martial {
public:
    Rogue(std::string name, int level);

    std::string kind() const override;
    int armorClass() const override;
    std::vector<std::string> portrait() const override;

protected:
    int extraD6(const Battle& battle) const override;
};
