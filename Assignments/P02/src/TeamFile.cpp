// TeamFile.cpp — provided. YOU add one line for your own class.

#include "TeamFile.h"

#include "Barbarian.h"
#include "Cleric.h"
#include "Fighter.h"
#include "Goblin.h"
#include "Ogre.h"
#include "Rogue.h"
#include "Skeleton.h"
#include "Wizard.h"
#include "Wyrmling.h"
// TODO (README Part 6): #include your class's header

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

// An if/else chain on the kind's name. It works, but every new class means
// editing this function. P03 replaces this pattern with a registry (the
// Factory pattern). Keep an eye on how it feels to add your class here.
std::unique_ptr<Character> makeCharacter(const std::string& kind, const std::string& name,
                                         int level) {
    if (kind == "Fighter")
        return std::make_unique<Fighter>(name, level);
    if (kind == "Barbarian")
        return std::make_unique<Barbarian>(name, level);
    if (kind == "Rogue")
        return std::make_unique<Rogue>(name, level);
    if (kind == "Wizard")
        return std::make_unique<Wizard>(name, level);
    if (kind == "Cleric")
        return std::make_unique<Cleric>(name, level);
    if (kind == "Goblin")
        return std::make_unique<Goblin>(name);
    if (kind == "Skeleton")
        return std::make_unique<Skeleton>(name);
    if (kind == "Ogre")
        return std::make_unique<Ogre>(name);
    if (kind == "Wyrmling")
        return std::make_unique<Wyrmling>(name);
    // TODO (README Part 6): your class
    throw std::invalid_argument("unknown character kind '" + kind + "'");
}

namespace {

bool isHeroKind(const std::string& kind) {
    return kind != "Goblin" && kind != "Skeleton" && kind != "Ogre" && kind != "Wyrmling";
}

}  // namespace

std::pair<Team, Team> loadTeams(const std::string& path) {
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("cannot open team file '" + path + "'");

    std::vector<Team> teams;
    std::string line;
    int lineNumber = 0;
    auto fail = [&](const std::string& msg) {
        throw std::runtime_error(path + " line " + std::to_string(lineNumber) + ": " + msg);
    };

    while (std::getline(in, line)) {
        ++lineNumber;
        std::istringstream words(line);
        std::string first;
        if (!(words >> first) || first[0] == '#')
            continue;

        if (first == "team") {
            std::string name;
            std::getline(words >> std::ws, name);
            if (name.empty())
                fail("a team needs a name");
            teams.emplace_back(name);
            continue;
        }

        if (teams.empty())
            fail("'" + first + "' comes before any 'team' line");
        std::string name;
        if (!(words >> name))
            fail("'" + first + "' needs a name");

        int level = 1;
        if (isHeroKind(first) && !(words >> level))
            fail(first + " " + name + " needs a level (1 to 5)");
        try {
            teams.back().add(makeCharacter(first, name, level));
        } catch (const std::exception& e) {
            fail(e.what());
        }
    }

    if (teams.size() != 2)
        throw std::runtime_error(path + ": needs exactly 2 teams, found " +
                                 std::to_string(teams.size()));
    for (const Team& t : teams)
        if (t.size() == 0)
            throw std::runtime_error(path + ": team '" + t.name() + "' has no members");
    return {std::move(teams[0]), std::move(teams[1])};
}
