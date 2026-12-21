#pragma once

#include "Monster.h"

// -----------------------------------------------------------------------
// Ogre — huge, slow, and it hits like a falling tree.
// (header provided; YOU write the TODOs in Ogre.cpp)
//
//   Stat block: AC 11 · HP 59 · STR 19  DEX 8  CON 16  INT 5  WIS 7  CHA 7
//   Greatclub: +6 to hit, 2d8 + 4 bludgeoning
//
// ADDED COMPONENTS
//   critRange()    BRUTAL: a critical hit on a d20 of 19 OR 20 (most
//                  characters need a 20). Character::attack asks
//                  critRange(), a virtual function, so overriding this ONE
//                  function changes how attack() behaves for Ogres only.
// -----------------------------------------------------------------------
class Ogre : public Monster {
public:
    explicit Ogre(std::string name);

    std::string kind() const override;
    int critRange() const override;
    std::vector<std::string> portrait() const override;
};
