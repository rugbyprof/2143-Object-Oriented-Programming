// Monster.cpp — YOU implement the functions marked TODO.

#include "Monster.h"

#include "Battle.h"

#include <cctype>
#include <utility>

namespace {

// "scimitar" -> "Scimitar"
[[maybe_unused]] std::string capitalized(std::string s) {
    if (!s.empty())
        s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    return s;
}

}  // namespace

Monster::Monster(std::string name, Abilities abilities, int hp, int ac, Weapon weapon,
                 int toHit, int damageBonus)
    : Character(std::move(name), 1, abilities), ac_(ac), weapon_(std::move(weapon)),
      toHit_(toHit), damageBonus_(damageBonus) {
    setMaxHp(hp);
}

const Weapon& Monster::weapon() const { return weapon_; }

int Monster::armorClass() const {
    (void)ac_;
    return 10;   // TODO
}

void Monster::weaponAttack(Battle& battle, Character& target) {
    (void)battle;   // TODO
    (void)target;
    (void)toHit_;
    (void)damageBonus_;
}

std::vector<Action> Monster::actions(Battle& battle) {
    std::vector<Action> list;
    (void)battle;   // TODO: one attack Action per living enemy (use capitalized(weapon_.name))
    return list;
}
