#pragma once

#include "Character.h"
#include "Controller.h"

#include <memory>
#include <ostream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Team — a named group of characters, and who controls them.
// (header provided; YOU implement the functions marked YOU in Team.cpp)
//
// A Team OWNS its characters: vector<unique_ptr<Character>>.
//   * pointers, because the characters are different types. A
//     vector<Character> can't hold them: Character is abstract, and a
//     Barbarian copied into a Character-sized slot would be SLICED.
//   * unique_ptr, so each character is deleted exactly once, when the team
//     goes away, and a Team can't be copied (only moved).
//
// Everything that hands characters OUT (members, living) returns plain
// Character* pointers: they let other code use a character without owning it.
// -----------------------------------------------------------------------
class Team {
public:
    // A null controller means AIController.
    explicit Team(std::string name, std::unique_ptr<Controller> controller = nullptr);

    const std::string& name() const;
    int size() const;

    void add(std::unique_ptr<Character> c);            // take ownership; ignores nullptr (provided)
    std::vector<Character*> members() const;          // YOU: every member, in order
    std::vector<Character*> living() const;           // YOU: members with hp > 0, in order
    bool isDefeated() const;                          // YOU: nobody living (an empty team is defeated)
    bool contains(const Character& c) const;          // YOU: is this exact object a member?

    Controller& controller();
    void setController(std::unique_ptr<Controller> controller);

    // YOU: the team name, then one line per member:
    //   The Lantern Company
    //     Brienne    Fighter    28/28 HP  AC 16
    //     Lyra       Rogue       0/24 HP  AC 14  (fallen)
    // (name and kind padded to 10 characters, hp right-aligned to 3)
    friend std::ostream& operator<<(std::ostream& os, const Team& team);

private:
    std::string name_;
    std::vector<std::unique_ptr<Character>> members_;
    std::unique_ptr<Controller> controller_;
};
