#pragma once

#include "Abilities.h"

#include <string>

// What kind of harm an attack does. Some creatures take half (resistance)
// or double (vulnerability) damage of certain types.  (provided)
enum class DamageType { Slashing, Piercing, Bludgeoning, Fire, Radiant };

inline std::string toString(DamageType t) {
    switch (t) {
        case DamageType::Slashing: return "slashing";
        case DamageType::Piercing: return "piercing";
        case DamageType::Bludgeoning: return "bludgeoning";
        case DamageType::Fire: return "fire";
        case DamageType::Radiant: return "radiant";
    }
    return "?";
}

// slashing, piercing, and bludgeoning are "physical" damage
inline bool isPhysical(DamageType t) {
    return t == DamageType::Slashing || t == DamageType::Piercing ||
           t == DamageType::Bludgeoning;
}

// -----------------------------------------------------------------------
// Weapon — a small value type.  (provided)
//
//   Weapon{"longsword", 1, 8, DamageType::Slashing, Ability::Str}
//   means: damage is 1d8 (one eight-sided die), slashing, and attack and
//   damage rolls add the STR modifier.
//
// Spells that make attack rolls (Fire Bolt) are described with a Weapon
// too: it's just "name, dice, damage type".
// -----------------------------------------------------------------------
struct Weapon {
    std::string name;
    int count = 1;                         // how many dice
    int sides = 6;                         // sides on each die
    DamageType type = DamageType::Slashing;
    Ability ability = Ability::Str;        // which modifier it uses

    std::string dice() const { return std::to_string(count) + "d" + std::to_string(sides); }
};
