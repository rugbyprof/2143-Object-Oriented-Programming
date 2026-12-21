#pragma once

#include "Monster.h"

// -----------------------------------------------------------------------
// Skeleton — rattling bones with a rusty sword.
// (header provided; YOU write the TODOs in Skeleton.cpp)
//
//   Stat block: AC 13 · HP 13 · STR 10  DEX 14  CON 15  INT 6  WIS 8  CHA 5
//   Shortsword: +4 to hit, 1d6 + 2 piercing
//
// ADDED COMPONENTS
//   takeDamage()   VULNERABLE to bludgeoning: bludgeoning damage is
//                  doubled, then Character::takeDamage. Other types unchanged.
//                  (The opposite of the Barbarian's resistance. A Cleric's
//                  mace hurts a Skeleton twice as much.)
// -----------------------------------------------------------------------
class Skeleton : public Monster {
public:
    explicit Skeleton(std::string name);

    std::string kind() const override;
    void takeDamage(int amount, DamageType type) override;
    std::vector<std::string> portrait() const override;
};
