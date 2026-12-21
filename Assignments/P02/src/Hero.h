#pragma once

#include "Character.h"

// -----------------------------------------------------------------------
// Hero — a Character with a level (1 to 5) that grows stronger as it
// levels up.  (header provided; abstract: no kind(), armorClass(), ...)
//
// ADDED COMPONENTS
//   hitDie_         the size of this class's hit die (d6 ... d12)
//   proficiency()   the bonus for things a hero is trained in
//   the HP formula  (in the constructor)
// -----------------------------------------------------------------------
class Hero : public Character {
public:
    // YOU: 2 + (level - 1) / 4     (levels 1-4: +2, level 5: +3)
    int proficiency() const;

protected:
    // YOU: throw std::invalid_argument unless 1 <= level <= 5. Then set
    // the maximum hp (setMaxHp) with the rules' formula:
    //   level 1:          hitDie + CON mod
    //   each level after: hitDie / 2 + 1 + CON mod
    // Example: Fighter (d10, CON mod +2) at level 3 = 12 + 8 + 8 = 28.
    Hero(std::string name, int level, Abilities abilities, int hitDie);

    int hitDie() const;

private:
    int hitDie_;
};
