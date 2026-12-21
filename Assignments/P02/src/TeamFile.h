#pragma once

#include "Character.h"
#include "Team.h"

#include <memory>
#include <string>
#include <utility>

// -----------------------------------------------------------------------
// Reading teams from a file.  (provided; YOU add your own class to
// makeCharacter)
//
//   # comments and blank lines are ignored
//   team The Lantern Company
//   Fighter   Brienne    3        <- kind, name, level (heroes need a level, 1 to 5)
//   Rogue     Lyra       3
//   team The Bonepile
//   Skeleton  Rattles             <- monsters don't have levels
//   Ogre      Grak
// -----------------------------------------------------------------------

// Builds one character. Throws std::invalid_argument for an unknown kind.
std::unique_ptr<Character> makeCharacter(const std::string& kind, const std::string& name,
                                         int level);

// Reads exactly two teams. Throws std::runtime_error (with the line number)
// for anything wrong with the file.
std::pair<Team, Team> loadTeams(const std::string& path);
