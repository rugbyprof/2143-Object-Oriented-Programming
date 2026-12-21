#pragma once

#include "BattleView.h"

#include <ostream>
#include <string>

// One line of text for an event, the exact format of the graded log:
//   Brienne -> Rattles: longsword 20 vs AC 13 CRIT, 14 slashing (Rattles 13 -> 0)  [d20=17 2d8=11]
std::string describe(const Event& event);

// Prints describe(event) for every event.  (provided)
class LogView : public BattleView {
public:
    explicit LogView(std::ostream& out);
    void show(const Event& event, const Battle& battle) override;

private:
    std::ostream& out_;
};
