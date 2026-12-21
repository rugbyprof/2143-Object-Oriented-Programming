#pragma once

#include "BattleView.h"
#include "Dice.h"
#include "Event.h"
#include "Team.h"

#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Battle — runs the game.  (header provided; YOU implement the functions
// marked YOU in Battle.cpp)
//
// Battle never asks a character what type it is. Every difference between
// a Wizard's turn and an Ogre's comes from virtual functions.
//
// A Battle OWNS both teams: they're MOVED in (a Team can't be copied).
// It only USES the dice and the view (references): main owns those.
// -----------------------------------------------------------------------
class Battle {
public:
    Battle(Team a, Team b, Dice& dice, BattleView& view);

    // YOU: runs the whole battle. Returns the winning team's name, or "draw".
    //   1. report a Start event (what = "<team A> vs <team B>")
    //   2. rollInitiative()
    //   3. for round 1 .. maxRounds:
    //        report a Round event (amount = the round)
    //        for each character in initiative order:
    //            stop the round as soon as either team is defeated;
    //            skip anyone who has fallen;
    //            takeTurn(*character)
    //        if a team is defeated: report Victory (what = the winner's
    //        name, amount = the round) and return the winner's name
    //   4. report Draw (amount = maxRounds) and return "draw"
    std::string run(int maxRounds = 20);

    // YOU: one character's turn.
    //   c.startTurn(*this); if c is still alive, get c.actions(*this);
    //   if there are any, ask c's team's controller to choose one, and run it.
    void takeTurn(Character& c);

    // YOU: the living members of the OTHER team, in team order.
    std::vector<Character*> enemiesOf(const Character& c) const;
    // YOU: the living members of c's own team (c included), in team order.
    std::vector<Character*> alliesOf(const Character& c) const;

    Dice& dice();
    int round() const;
    const Team& teamA() const;
    const Team& teamB() const;

    // Attaches the rolls made since the last report, then shows the event.
    void report(Event e);

private:
    Team a_;
    Team b_;
    Dice& dice_;
    BattleView& view_;
    int round_ = 0;
    std::vector<Character*> order_;   // initiative order (Battle doesn't own these)

    // YOU: every living character, team A first, then team B (team order),
    // rolls d20 + initiativeBonus(). Sort by that total, highest first;
    // ties go to the higher DEX score; still tied: keep the original order
    // (std::stable_sort). Store the result in order_ and report an
    // Initiative event: what = "Lyra 21, Snik 17, ..." in that order.
    void rollInitiative();

    // provided: the team c is on, and the other one. Throw std::logic_error
    // if c isn't in this battle.
    const Team& teamOf(const Character& c) const;
    const Team& otherTeam(const Character& c) const;
    Team& teamOf(const Character& c);
};
