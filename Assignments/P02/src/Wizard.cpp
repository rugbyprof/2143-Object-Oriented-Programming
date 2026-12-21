// Wizard.cpp — YOU implement the functions marked TODO.

#include "Wizard.h"

#include "Battle.h"

#include <utility>

Wizard::Wizard(std::string name, int level)
    : Caster(std::move(name), level, Abilities{8, 14, 13, 16, 12, 10}, 6, Ability::Int) {}

std::string Wizard::kind() const { return "Wizard"; }

int Wizard::armorClass() const {
    return 10;   // TODO
}

Weapon Wizard::fireBolt() const {
    return Weapon{"Fire Bolt", 1, 10, DamageType::Fire, Ability::Int};   // TODO: 2d10 at level 5
}

std::vector<Action> Wizard::actions(Battle& battle) {
    std::vector<Action> list;
    (void)battle;   // TODO: Fire Bolt at each enemy, then Burning Hands (see Wizard.h)
    return list;
}

void Wizard::burningHands(Battle& battle) {
    (void)battle;   // TODO: spend a slot; saveAttack on the first 3 living enemies
}

std::vector<std::string> Wizard::portrait() const {
    return {R"(     /\   * )",
            R"(    /__\  | )",
            R"(   (o.o)  | )",
            R"(  /|~~~|\-+ )",
            R"(   /___\  | )"};
}
