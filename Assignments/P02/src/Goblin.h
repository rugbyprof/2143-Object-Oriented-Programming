#pragma once

#include "Monster.h"

// -----------------------------------------------------------------------
// Goblin — small, quick, and mean.  (provided: a COMPLETE example)
//
//   Stat block: AC 15 · HP 7 · STR 8  DEX 14  CON 10  INT 10  WIS 8  CHA 8
//   Scimitar: +4 to hit, 1d6 + 2 slashing
//
// ADDED COMPONENTS
//   none beyond its stat block: everything else comes from Monster.
//   That's the smallest a concrete class can be: a constructor that fills
//   in the base class, plus the pure virtual functions it must provide.
// -----------------------------------------------------------------------
class Goblin : public Monster {
public:
    explicit Goblin(std::string name);

    std::string kind() const override;
    std::vector<std::string> portrait() const override;
};
