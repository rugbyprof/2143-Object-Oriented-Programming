// Dice.cpp — provided.

#include "Dice.h"

#include <stdexcept>
#include <utility>

int Dice::roll(int sides) {
    int r = rollOne(sides);
    history_.push_back("d" + std::to_string(sides) + "=" + std::to_string(r));
    return r;
}

int Dice::roll(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; ++i)
        total += rollOne(sides);
    history_.push_back(std::to_string(count) + "d" + std::to_string(sides) + "=" +
                       std::to_string(total));
    return total;
}

std::vector<std::string> Dice::takeHistory() {
    std::vector<std::string> out = std::move(history_);
    history_.clear();
    return out;
}

RandomDice::RandomDice(unsigned seed) : engine_(seed) {}

int RandomDice::rollOne(int sides) {
    return 1 + static_cast<int>(engine_() % static_cast<unsigned>(sides));
}

ScriptedDice::ScriptedDice(std::vector<int> values) : values_(std::move(values)) {}

int ScriptedDice::remaining() const { return static_cast<int>(values_.size() - next_); }

int ScriptedDice::rollOne(int sides) {
    if (next_ >= values_.size())
        throw std::logic_error("ScriptedDice ran out of numbers (a d" + std::to_string(sides) +
                               " was rolled)");
    int r = values_[next_++];
    if (r < 1 || r > sides)
        throw std::logic_error("ScriptedDice: " + std::to_string(r) + " doesn't fit a d" +
                               std::to_string(sides));
    return r;
}
