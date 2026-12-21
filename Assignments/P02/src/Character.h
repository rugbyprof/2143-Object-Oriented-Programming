#pragma once

#include "Abilities.h"
#include "Action.h"
#include "Weapon.h"

#include <string>
#include <vector>

class Battle;

// -----------------------------------------------------------------------
// Character — the abstract base of every hero and monster.
// (header provided; YOU implement the functions marked YOU in Character.cpp)
//
//                          Character
//              ┌───────────────┴────────────────┐
//            Hero                            Monster
//      ┌───────┴────────┐          ┌───────┬────┴────┬──────────┐
//   Martial           Caster     Goblin Skeleton    Ogre    Wyrmling
//  ┌───┼─────┐       ┌───┴───┐
// Fighter Barbarian Rogue  Wizard Cleric
//
// Character, Hero, Martial, Caster, and Monster are ABSTRACT: each has at
// least one pure virtual function, so you can't create one. Only the ten
// classes at the bottom are concrete.
//
// The rules are from the System Reference Document 5.1 (CC BY 4.0).
// -----------------------------------------------------------------------
class Character {
public:
    virtual ~Character() = default;   // virtual: Teams delete Characters through base pointers

    // ---- identity ----
    const std::string& name() const;
    int level() const;
    virtual std::string kind() const = 0;   // "Fighter", "Goblin", ...
    const Abilities& abilities() const;

    // ---- ability modifiers ----
    // YOU: the rules' formula, floor((score - 10) / 2):
    //   8 -> -1,  9 -> -1,  10 -> 0,  11 -> 0,  16 -> +3,  1 -> -5
    // Careful: C++ integer division truncates toward zero, so (9 - 10) / 2
    // is 0, not -1.
    static int abilityModifier(int score);
    int mod(Ability a) const;   // abilityModifier of one of my scores

    // ---- hit points ----
    int hp() const;
    int maxHp() const;
    bool isAlive() const;   // hp > 0

    // YOU: hp goes down by amount, but never below 0.
    // VIRTUAL so Barbarian (resistance) and Skeleton (vulnerability) can
    // change the amount first, then call this version.
    virtual void takeDamage(int amount, DamageType type);

    // YOU: hp goes up by amount, but never above maxHp. Returns how much
    // hp was actually restored. The fallen (hp 0) can't be healed: return 0.
    int heal(int amount);

    // ---- defense and turn order ----
    virtual int armorClass() const = 0;
    virtual int saveBonus(Ability a) const;   // mod(a)
    int initiativeBonus() const;              // mod(DEX)

    // A d20 roll of critRange() or more is a CRITICAL hit. 20 for most;
    // Ogre overrides it to 19.
    virtual int critRange() const;

    // ---- taking a turn ----
    // Called at the start of each of my turns. Does nothing here;
    // Wyrmling overrides it to try to recharge its breath.
    virtual void startTurn(Battle& battle);

    // Everything I can do right now, as Actions (see Action.h).
    virtual std::vector<Action> actions(Battle& battle) = 0;

    // ASCII art for the arena view: exactly 5 lines, each 12 characters wide.
    virtual std::vector<std::string> portrait() const = 0;

protected:
    // Only derived classes construct a Character. hp starts at 1 until a
    // derived constructor calls setMaxHp.
    Character(std::string name, int level, Abilities abilities);
    void setMaxHp(int hp);   // sets maxHp AND hp

    // YOU: THE attack, shared by weapons, Fire Bolt, maces, and claws.
    //   1. roll the d20.
    //   2. critical if d20 >= critRange(): always hits.
    //      natural 1: always misses.
    //      otherwise hit if d20 + toHit >= target.armorClass().
    //   3. on a hit: damage = weapon.count d weapon.sides (TWICE as many dice
    //      on a critical) + damageBonus; then, if extraD6 > 0, add
    //      extraD6 d6 (also doubled on a critical). Never below 0.
    //      target.takeDamage(damage, weapon.type).
    //   4. report ONE Attack event (fields in Event.h). amount = the damage
    //      rolled (before the target's resistances); hpBefore/hpAfter show
    //      what it really lost.
    //   5. if the target was alive and now isn't, report a Fall event.
    // Rolls, in order: d20; [if hit] damage dice; [if hit and extraD6] the d6s.
    // Returns true on a hit.
    bool attack(Battle& battle, Character& target, const Weapon& weapon,
                int toHit, int damageBonus, int extraD6 = 0);

    // YOU: an effect every target must SAVE against (Burning Hands, Fire Breath).
    //   1. roll the damage ONCE: count d sides.
    //   2. for each target, in order: d20 + target->saveBonus(save) >= dc
    //      means SAVED. Failed: full damage. Saved: half (rounded down) if
    //      halfOnSave, otherwise none. If the damage is above 0,
    //      target->takeDamage(...).
    //   3. one Save event per target (against = dc; success = saved;
    //      amount = the damage applied to that target), then a Fall
    //      event if that target dropped.
    // Rolls, in order: the damage dice; then each target's d20.
    void saveAttack(Battle& battle, const std::vector<Character*>& targets,
                    const std::string& what, int count, int sides, DamageType type,
                    Ability save, int dc, bool halfOnSave);

    // Heals target by amount and reports a Heal event.  (provided)
    void healTarget(Battle& battle, Character& target, const std::string& what, int amount);

    // Reports an Ability event: "<my name>: <what>".  (provided)
    void announce(Battle& battle, const std::string& what);

private:
    std::string name_;
    int level_;
    Abilities abilities_;
    int maxHp_ = 1;
    int hp_ = 1;
};
