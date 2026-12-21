// Goblin.cpp — provided: a complete example.

#include "Goblin.h"

#include <utility>

Goblin::Goblin(std::string name)
    : Monster(std::move(name), Abilities{8, 14, 10, 10, 8, 8}, 7, 15,
              Weapon{"scimitar", 1, 6, DamageType::Slashing, Ability::Dex}, 4, 2) {}

std::string Goblin::kind() const { return "Goblin"; }

std::vector<std::string> Goblin::portrait() const {
    return {R"(  \ .-. /   )",
            R"(   (o.O)  / )",
            R"(   /|=|\ /  )",
            R"(    / \     )",
            R"(   ^   ^    )"};
}
