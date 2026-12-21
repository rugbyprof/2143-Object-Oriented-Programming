#pragma once

#include <functional>
#include <string>

class Battle;

// -----------------------------------------------------------------------
// Action — one thing a character can do on its turn.  (provided)
//
//   Action{"Attack Snik with longsword", 1, [this, target](Battle& b) { weaponAttack(b, *target); }}
//
// Each character's actions() builds the list of what it can do RIGHT NOW
// (a spent spell slot means no Burning Hands). Then a Controller picks
// one, and Battle calls its run function:
//   * AIController     picks the highest priority (dice break ties)
//   * HumanController  shows the labels as a numbered menu
// The menu and the AI see exactly the same list.
//
// 'run' is a std::function holding a LAMBDA. The lambda captures what it
// needs (this, the target) so it can do the work later, when chosen.
// -----------------------------------------------------------------------
struct Action {
    std::string label;                  // shown in the menu
    int priority = 1;                   // AIController picks the highest
    std::function<void(Battle&)> run;   // does it
};
