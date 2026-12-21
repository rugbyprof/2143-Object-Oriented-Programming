#pragma once

#include "Character.h"

// -----------------------------------------------------------------------
// Monster — a Character described by a fixed "stat block" instead of a
// level.  (header provided; abstract: no kind(), portrait())
//
// ADDED COMPONENTS
//   ac_, weapon_, toHit_, damageBonus_   straight from the stat block
//   armorClass()      returns ac_
//   weaponAttack()    attack(battle, target, weapon_, toHit_, damageBonus_)
//   actions()         "<weapon> <enemy>" for each living enemy
// -----------------------------------------------------------------------
class Monster : public Character {
public:
    int armorClass() const override;   // YOU

    // YOU: one Action per living enemy, in team order:
    //   label "<Weapon> <name>" (for example "Scimitar Brienne"), priority 1,
    //   run: weaponAttack(battle, *that enemy)
    std::vector<Action> actions(Battle& battle) override;

protected:
    // Monsters are always level 1. Sets maxHp to hp.
    Monster(std::string name, Abilities abilities, int hp, int ac, Weapon weapon,
            int toHit, int damageBonus);

    const Weapon& weapon() const;
    void weaponAttack(Battle& battle, Character& target);   // YOU

private:
    int ac_;
    Weapon weapon_;
    int toHit_;
    int damageBonus_;
};
