// Character.cpp — YOU implement the functions marked TODO.

#include "Character.h"

#include "Battle.h"
#include "Event.h"

#include <algorithm>
#include <cmath>
#include <utility>

// ---- provided ----

Character::Character(std::string name, int level, Abilities abilities)
    : name_(std::move(name)), level_(level), abilities_(abilities) {}

const std::string& Character::name() const { return name_; }
int Character::level() const { return level_; }
const Abilities& Character::abilities() const { return abilities_; }

int Character::mod(Ability a) const { return abilityModifier(abilities_.score(a)); }

int Character::hp() const { return hp_; }
int Character::maxHp() const { return maxHp_; }
bool Character::isAlive() const { return hp_ > 0; }

void Character::setMaxHp(int hp) {
    maxHp_ = hp;
    hp_ = hp;
}

int Character::saveBonus(Ability a) const { return mod(a); }
int Character::initiativeBonus() const { return mod(Ability::Dex); }
int Character::critRange() const { return 20; }
void Character::startTurn(Battle&) {}

void Character::healTarget(Battle& battle, Character& target, const std::string& what, int amount) {
    Event e;
    e.kind = EventKind::Heal;
    e.actor = this;
    e.target = &target;
    e.what = what;
    e.hpBefore = target.hp();
    e.amount = target.heal(amount);
    e.hpAfter = target.hp();
    battle.report(e);
}

void Character::announce(Battle& battle, const std::string& what) {
    Event e;
    e.kind = EventKind::Ability;
    e.actor = this;
    e.what = what;
    battle.report(e);
}

// ---- YOU ----

int Character::abilityModifier(int score) {
    (void)score;
    return 0;   // TODO: floor((score - 10) / 2), correct for odd scores below 10 too
}

void Character::takeDamage(int amount, DamageType type) {
    (void)type;   // the base version doesn't care about the type
    (void)amount;   // TODO: lose amount hp, never below 0
}

int Character::heal(int amount) {
    (void)amount;
    return 0;   // TODO: never above maxHp; the fallen can't be healed
}

bool Character::attack(Battle& battle, Character& target, const Weapon& weapon,
                       int toHit, int damageBonus, int extraD6) {
    // TODO: see the steps in Character.h
    (void)battle;
    (void)target;
    (void)weapon;
    (void)toHit;
    (void)damageBonus;
    (void)extraD6;
    return false;
}

void Character::saveAttack(Battle& battle, const std::vector<Character*>& targets,
                           const std::string& what, int count, int sides, DamageType type,
                           Ability save, int dc, bool halfOnSave) {
    // TODO: see the steps in Character.h
    (void)battle;
    (void)targets;
    (void)what;
    (void)count;
    (void)sides;
    (void)type;
    (void)save;
    (void)dc;
    (void)halfOnSave;
}
