// Controller.cpp — provided.

#include "Controller.h"

#include "Battle.h"
#include "Character.h"

#include <stdexcept>
#include <utility>

size_t AIController::choose(Character&, const std::vector<Action>& actions, Battle& battle) {
    int best = actions.front().priority;
    for (const Action& a : actions)
        best = std::max(best, a.priority);

    std::vector<size_t> tied;
    for (size_t i = 0; i < actions.size(); ++i)
        if (actions[i].priority == best)
            tied.push_back(i);

    if (tied.size() == 1)
        return tied.front();
    return tied[static_cast<size_t>(battle.dice().roll(static_cast<int>(tied.size())) - 1)];
}

HumanController::HumanController(std::string player, std::istream& in, std::ostream& out)
    : player_(std::move(player)), in_(in), out_(out) {}

size_t HumanController::choose(Character& actor, const std::vector<Action>& actions, Battle&) {
    out_ << "\n" << player_ << ": " << actor.name() << " the " << actor.kind() << " (HP "
         << actor.hp() << "/" << actor.maxHp() << ") — choose an action:\n";
    for (size_t i = 0; i < actions.size(); ++i)
        out_ << "  " << (i + 1) << ") " << actions[i].label << "\n";

    std::string line;
    while (true) {
        out_ << "> " << std::flush;
        if (!std::getline(in_, line))
            throw std::runtime_error("input ended before the battle did");
        try {
            size_t used = 0;
            int n = std::stoi(line, &used);
            if (used == line.size() && n >= 1 && n <= static_cast<int>(actions.size()))
                return static_cast<size_t>(n - 1);
        } catch (const std::exception&) {
        }
        out_ << "Please enter a number from 1 to " << actions.size() << ".\n";
    }
}

ScriptedController::ScriptedController(std::vector<size_t> picks) : picks_(std::move(picks)) {}

size_t ScriptedController::choose(Character&, const std::vector<Action>& actions, Battle&) {
    if (next_ >= picks_.size())
        throw std::logic_error("ScriptedController ran out of choices");
    size_t pick = picks_[next_++];
    if (pick >= actions.size())
        throw std::logic_error("ScriptedController: choice " + std::to_string(pick) +
                               " but only " + std::to_string(actions.size()) + " actions");
    return pick;
}
