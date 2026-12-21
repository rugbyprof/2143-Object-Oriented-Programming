// Battle.cpp — YOU implement the functions marked TODO.

#include "Battle.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

// ---- provided ----

Battle::Battle(Team a, Team b, Dice& dice, BattleView& view)
    : a_(std::move(a)), b_(std::move(b)), dice_(dice), view_(view) {}

Dice& Battle::dice() { return dice_; }
int Battle::round() const { return round_; }
const Team& Battle::teamA() const { return a_; }
const Team& Battle::teamB() const { return b_; }

void Battle::report(Event e) {
    e.rolls = dice_.takeHistory();
    view_.show(e, *this);
}

const Team& Battle::teamOf(const Character& c) const {
    if (a_.contains(c))
        return a_;
    if (b_.contains(c))
        return b_;
    throw std::logic_error(c.name() + " is not in this battle");
}

const Team& Battle::otherTeam(const Character& c) const {
    return &teamOf(c) == &a_ ? b_ : a_;
}

Team& Battle::teamOf(const Character& c) {
    return const_cast<Team&>(static_cast<const Battle&>(*this).teamOf(c));
}

// ---- YOU ----

std::vector<Character*> Battle::enemiesOf(const Character& c) const {
    (void)c;
    return {};   // TODO
}

std::vector<Character*> Battle::alliesOf(const Character& c) const {
    (void)c;
    return {};   // TODO
}

void Battle::rollInitiative() {
    // TODO: see Battle.h
}

void Battle::takeTurn(Character& c) {
    (void)c;   // TODO: see Battle.h
}

std::string Battle::run(int maxRounds) {
    (void)maxRounds;   // TODO: see Battle.h
    return "draw";
}
