// Ogre.cpp — YOU implement the functions marked TODO.

#include "Ogre.h"

#include <utility>

Ogre::Ogre(std::string name)
    : Monster(std::move(name), Abilities{19, 8, 16, 5, 7, 7}, 59, 11,
              Weapon{"greatclub", 2, 8, DamageType::Bludgeoning, Ability::Str}, 6, 4) {}

std::string Ogre::kind() const { return "Ogre"; }

int Ogre::critRange() const {
    return Monster::critRange();   // TODO: Brutal
}

std::vector<std::string> Ogre::portrait() const {
    return {R"(   .-""-.   )",
            R"(  ( O  O ) _)",
            R"(  /|####|\/ )",
            R"(   |####|/  )",
            R"(   /    \   )"};
}
