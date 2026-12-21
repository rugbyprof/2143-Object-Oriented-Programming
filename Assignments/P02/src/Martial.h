#pragma once

#include "Hero.h"

// -----------------------------------------------------------------------
// Martial — a Hero who fights with a weapon.  (header provided; abstract)
//
// ADDED COMPONENTS
//   weapon_            a Martial hero HAS A Weapon (composition)
//   attackBonus()      weapon's ability mod + proficiency
//   damageBonus()      weapon's ability mod            VIRTUAL: Barbarian adds rage
//   extraD6()          extra d6s on a hit: 0            VIRTUAL: Rogue's Sneak Attack
//   weaponAttack()     one attack with all of the above
//   actions()          "Attack <enemy> with <weapon>" for each living enemy
// -----------------------------------------------------------------------
class Martial : public Hero {
public:
    const Weapon& weapon() const;

    // YOU: one Action per living enemy, in team order (battle.enemiesOf):
    //   label "Attack <name> with <weapon>", priority 1,
    //   run: weaponAttack(battle, *that enemy)
    std::vector<Action> actions(Battle& battle) override;

protected:
    Martial(std::string name, int level, Abilities abilities, int hitDie, Weapon weapon);

    int attackBonus() const;                          // YOU
    virtual int damageBonus() const;                  // YOU
    virtual int extraD6(const Battle& battle) const;  // provided: 0

    // YOU: attack(battle, target, weapon_, attackBonus(), damageBonus(), extraD6(battle))
    void weaponAttack(Battle& battle, Character& target);

private:
    Weapon weapon_;
};
