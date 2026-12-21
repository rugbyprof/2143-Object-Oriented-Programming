#pragma once

#include <string>

// The six ability scores of the tabletop rules.  (provided)
enum class Ability { Str, Dex, Con, Int, Wis, Cha };

inline std::string abilityName(Ability a) {
    switch (a) {
        case Ability::Str: return "STR";
        case Ability::Dex: return "DEX";
        case Ability::Con: return "CON";
        case Ability::Int: return "INT";
        case Ability::Wis: return "WIS";
        case Ability::Cha: return "CHA";
    }
    return "?";
}

// A character's six scores. Typical values are 8 to 18; 10 is average.
struct Abilities {
    int str = 10;
    int dex = 10;
    int con = 10;
    int intel = 10;   // "int" is a C++ keyword, so the member is "intel"
    int wis = 10;
    int cha = 10;

    int score(Ability a) const {
        switch (a) {
            case Ability::Str: return str;
            case Ability::Dex: return dex;
            case Ability::Con: return con;
            case Ability::Int: return intel;
            case Ability::Wis: return wis;
            case Ability::Cha: return cha;
        }
        return 10;
    }
};
