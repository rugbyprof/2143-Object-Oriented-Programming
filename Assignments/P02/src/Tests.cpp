// Tests.cpp — unit tests for Party Battle.
//
// The PROVIDED tests use ScriptedDice: every die roll is chosen by the
// test, so each result is exact. They fail until your code is right, so
// use them as a checklist. Then write your own in yours().
//
//   ./build/battle --test        (run it from the P02 folder)

#include "Tests.h"

#include "Barbarian.h"
#include "Battle.h"
#include "Cleric.h"
#include "Fighter.h"
#include "Game.h"
#include "Goblin.h"
#include "LogView.h"
#include "Ogre.h"
#include "Rogue.h"
#include "Skeleton.h"
#include "Team.h"
#include "TeamFile.h"
#include "Test.h"
#include "Wizard.h"
#include "Wyrmling.h"

#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

// Makes a T, adds it to a team (which takes ownership), and returns a
// plain pointer so the test can still look at it.
//   Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
// (A "variadic template": Args... is any number of constructor arguments.)
template <typename T, typename... Args>
T* addTo(Team& team, Args... args) {
    auto c = std::make_unique<T>(args...);
    T* raw = c.get();
    team.add(std::move(c));
    return raw;
}

// Two teams, a log, and scripted dice. Add characters, then begin().
struct Fixture {
    Team heroes{"Heroes"};
    Team monsters{"Monsters"};
    std::ostringstream log;
    LogView view{log};
    std::unique_ptr<ScriptedDice> dice;
    std::unique_ptr<Battle> battle;

    Battle& begin(std::vector<int> rolls) {
        dice = std::make_unique<ScriptedDice>(std::move(rolls));
        battle = std::make_unique<Battle>(std::move(heroes), std::move(monsters), *dice, view);
        return *battle;
    }

    // The log so far, one string per line.
    std::vector<std::string> lines() const {
        std::vector<std::string> out;
        std::istringstream in(log.str());
        std::string line;
        while (std::getline(in, line))
            out.push_back(line);
        return out;
    }
    std::string line(size_t i) const {
        auto all = lines();
        return i < all.size() ? all[i] : "(no line " + std::to_string(i) + ")";
    }
};

// Compares playGame's log for a seed with an expected log file.
void checkSeededLog(TestReport& t, const std::string& teamFile, unsigned seed,
                    const std::string& expectedFile) {
    Options opt;
    opt.teamFile = teamFile;
    opt.seed = seed;
    opt.seedGiven = true;
    std::ostringstream actual;
    playGame(opt, actual);

    std::ifstream in(expectedFile);
    if (!in) {
        t.expect(expectedFile, false, "can't open it (run --test from the P02 folder)");
        return;
    }
    std::istringstream got(actual.str());
    std::string want, have;
    int lineNo = 0;
    while (true) {
        ++lineNo;
        bool w = static_cast<bool>(std::getline(in, want));
        bool h = static_cast<bool>(std::getline(got, have));
        if (!w && !h)
            break;
        if (!w || !h || want != have) {
            t.expect(teamFile + " --seed " + std::to_string(seed) + " matches " + expectedFile,
                     false,
                     "first difference at line " + std::to_string(lineNo) + "\n     expected: " +
                         (w ? want : "(end of file)") + "\n     yours:    " +
                         (h ? have : "(end of log)"));
            return;
        }
    }
    t.expect(teamFile + " --seed " + std::to_string(seed) + " matches " + expectedFile, true, "");
}

void provided(TestReport& t) {
    t.group("Formulas", [&] {
        t.check("abilityModifier(10)", Character::abilityModifier(10), 0);
        t.check("abilityModifier(11)", Character::abilityModifier(11), 0);
        t.check("abilityModifier(16)", Character::abilityModifier(16), 3);
        t.check("abilityModifier(9) rounds DOWN", Character::abilityModifier(9), -1);
        t.check("abilityModifier(8)", Character::abilityModifier(8), -1);
        t.check("abilityModifier(1)", Character::abilityModifier(1), -5);
        t.check("proficiency at level 1", Fighter("A", 1).proficiency(), 2);
        t.check("proficiency at level 4", Fighter("A", 4).proficiency(), 2);
        t.check("proficiency at level 5", Fighter("A", 5).proficiency(), 3);
        t.checkThrows<std::invalid_argument>("level 0 throws", [] { Fighter("A", 0); });
        t.checkThrows<std::invalid_argument>("level 6 throws", [] { Rogue("A", 6); });
    });

    t.group("Hit points and armor class", [&] {
        t.check("Fighter 3 hp", Fighter("A", 3).maxHp(), 28);
        t.check("Fighter AC", Fighter("A", 3).armorClass(), 16);
        t.check("Barbarian 3 hp", Barbarian("A", 3).maxHp(), 32);
        t.check("Barbarian AC (10 + DEX + CON)", Barbarian("A", 3).armorClass(), 13);
        t.check("Rogue 3 hp", Rogue("A", 3).maxHp(), 24);
        t.check("Rogue AC", Rogue("A", 3).armorClass(), 14);
        t.check("Wizard 3 hp", Wizard("A", 3).maxHp(), 17);
        t.check("Wizard AC", Wizard("A", 3).armorClass(), 12);
        t.check("Cleric 3 hp", Cleric("A", 3).maxHp(), 21);
        t.check("Cleric AC", Cleric("A", 3).armorClass(), 18);
        t.check("Wizard 3 save DC", Wizard("A", 3).spellSaveDC(), 13);
        t.check("Wizard 3 slots", Wizard("A", 3).slotsLeft(), 4);
        t.check("Goblin hp / AC", Goblin("G").maxHp() * 100 + Goblin("G").armorClass(), 715);
        t.check("Skeleton AC", Skeleton("S").armorClass(), 13);
        t.check("Ogre hp", Ogre("O").maxHp(), 59);
        t.check("Wyrmling AC", Wyrmling("W").armorClass(), 17);
    });

    t.group("Damage and healing", [&] {
        Fighter f("Brienne", 3);
        f.takeDamage(10, DamageType::Fire);
        t.check("takeDamage", f.hp(), 18);
        t.check("heal returns what it restored", f.heal(50), 10);
        t.check("heal stops at maxHp", f.hp(), 28);
        f.takeDamage(99, DamageType::Slashing);
        t.check("hp never goes below 0", f.hp(), 0);
        t.check("fallen", f.isAlive(), false);
        t.check("the fallen can't be healed", f.heal(5), 0);

        Skeleton s("Rattles");
        s.takeDamage(5, DamageType::Bludgeoning);
        t.check("Skeleton: bludgeoning doubled", s.hp(), 3);
        Skeleton s2("Clatter");
        s2.takeDamage(5, DamageType::Piercing);
        t.check("Skeleton: piercing normal", s2.hp(), 8);
    });

    t.group("Attacks", [&] {
        Fixture f;
        Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
        Goblin* snik = addTo<Goblin>(f.monsters, "Snik");
        Battle& b = f.begin({9, 12, 5});
        b.takeTurn(*brienne);   // d20 9: 9 + 5 = 14 vs AC 15
        t.check("miss", f.line(0), std::string("Brienne -> Snik: longsword 14 vs AC 15 MISS  [d20=9]"));
        b.takeTurn(*brienne);   // d20 12: 17 vs 15, 1d8 5 + 3 = 8
        t.check("hit", f.line(1),
                std::string("Brienne -> Snik: longsword 17 vs AC 15 HIT, 8 slashing (Snik 7 -> 0)  [d20=12 1d8=5]"));
        t.check("falls", f.line(2), std::string("Snik falls!"));
        t.check("Snik is down", snik->isAlive(), false);
    });

    t.group("Critical hits", [&] {
        Fixture f;
        Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
        Ogre* grak = addTo<Ogre>(f.monsters, "Grak");
        Battle& b = f.begin({20, 4, 6, 19, 3, 3, 3, 3});
        b.takeTurn(*brienne);   // natural 20: 2d8 = 10, + 3
        t.check("a natural 20 doubles the dice", f.line(0),
                std::string("Brienne -> Grak: longsword 25 vs AC 11 CRIT, 13 slashing (Grak 59 -> 46)  [d20=20 2d8=10]"));
        b.takeTurn(*grak);      // Ogre: 19 is a crit too; 4d8 = 12, + 4
        t.check("Ogre crits on 19", f.line(1),
                std::string("Grak -> Brienne: greatclub 25 vs AC 16 CRIT, 16 bludgeoning (Brienne 28 -> 12)  [d20=19 4d8=12]"));
    });

    t.group("Barbarian: Rage", [&] {
        Fixture f;
        Barbarian* brom = addTo<Barbarian>(f.heroes, "Brom", 3);
        Goblin* snik = addTo<Goblin>(f.monsters, "Snik");
        Battle& b = f.begin({15, 6, 10, 6});
        b.takeTurn(*brom);   // Rage has priority 5: no roll
        t.check("rages first", f.line(0), std::string("Brom: Rage"));
        t.check("isRaging", brom->isRaging(), true);
        b.takeTurn(*snik);   // 15 + 4 = 19 hits; 6 + 2 = 8 slashing, halved to 4
        t.check("resists physical damage", brom->hp(), 28);
        b.takeTurn(*brom);   // 10 + 5 = 15 hits; 6 + 3 + 2 (rage) = 11
        t.check("rage adds 2 damage", f.line(2),
                std::string("Brom -> Snik: greataxe 15 vs AC 15 HIT, 11 slashing (Snik 7 -> 0)  [d20=10 1d12=6]"));
    });

    t.group("Rogue: Sneak Attack", [&] {
        Fixture f;
        Rogue* lyra = addTo<Rogue>(f.heroes, "Lyra", 3);
        addTo<Fighter>(f.heroes, "Brienne", 3);
        addTo<Ogre>(f.monsters, "Grak");
        Battle& b = f.begin({13, 2, 3, 4});
        b.takeTurn(*lyra);   // 13 + 5 hits; 1d6 2 + 3, Sneak Attack 2d6 = 7
        t.check("with an ally: +2d6", f.line(0),
                std::string("Lyra -> Grak: shortsword 18 vs AC 11 HIT, 12 piercing (Grak 59 -> 47)  [d20=13 1d6=2 2d6=7]"));

        Fixture alone;
        Rogue* solo = addTo<Rogue>(alone.heroes, "Lyra", 3);
        addTo<Ogre>(alone.monsters, "Grak");
        Battle& b2 = alone.begin({13, 2});
        b2.takeTurn(*solo);
        t.check("alone: no Sneak Attack", alone.line(0),
                std::string("Lyra -> Grak: shortsword 18 vs AC 11 HIT, 5 piercing (Grak 59 -> 54)  [d20=13 1d6=2]"));
    });

    t.group("Wizard: Burning Hands", [&] {
        Fixture f;
        Wizard* sera = addTo<Wizard>(f.heroes, "Seraphine", 3);
        addTo<Goblin>(f.monsters, "Snik");
        addTo<Goblin>(f.monsters, "Snak");
        Battle& b = f.begin({3, 4, 5, 15, 5});
        b.takeTurn(*sera);   // priority 2 beats Fire Bolt; 3d6 = 12; saves 17 and 7 vs DC 13
        t.check("Snik saves: half", f.line(0),
                std::string("Seraphine -> Snik: Burning Hands, save 17 vs DC 13 SAVED, 6 fire (Snik 7 -> 1)  [3d6=12 d20=15]"));
        t.check("Snak fails: full", f.line(1),
                std::string("Seraphine -> Snak: Burning Hands, save 7 vs DC 13 FAILED, 12 fire (Snak 7 -> 0)  [d20=5]"));
        t.check("a slot is spent", sera->slotsLeft(), 3);
    });

    t.group("Cleric and Fighter: healing", [&] {
        Fixture f;
        Cleric* tobin = addTo<Cleric>(f.heroes, "Tobin", 3);
        Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
        addTo<Ogre>(f.monsters, "Grak");
        brienne->takeDamage(20, DamageType::Bludgeoning);   // 8 / 28
        Battle& b = f.begin({5, 6});
        b.takeTurn(*tobin);     // Cure Wounds (priority 3): 1d8 5 + 3
        t.check("Cure Wounds", f.line(0),
                std::string("Tobin -> Brienne: Cure Wounds heals 8 (Brienne 8 -> 16)  [1d8=5]"));
        brienne->takeDamage(4, DamageType::Bludgeoning);    // 12 / 28
        b.takeTurn(*brienne);   // Second Wind (priority 4): 1d10 6 + 3
        t.check("Second Wind", brienne->hp(), 21);
        brienne->takeDamage(15, DamageType::Bludgeoning);   // 6 / 28
        t.check("Second Wind only once", brienne->actions(b).size(), static_cast<size_t>(1));
    });

    t.group("Wyrmling: Fire Breath and recharge", [&] {
        Fixture f;
        addTo<Fighter>(f.heroes, "Brienne", 3);
        addTo<Cleric>(f.heroes, "Tobin", 3);
        Wyrmling* cinder = addTo<Wyrmling>(f.monsters, "Cinder");
        Battle& b = f.begin({1, 2, 3, 4, 5, 6, 1, 12, 5, 3, 6});
        b.takeTurn(*cinder);    // ready: no recharge roll; breath 7d6 = 22
        t.check("breath: Brienne saves", f.line(0),
                std::string("Cinder -> Brienne: Fire Breath, save 13 vs DC 13 SAVED, 11 fire (Brienne 28 -> 17)  [7d6=22 d20=12]"));
        t.check("breath: Tobin fails", f.line(1),
                std::string("Cinder -> Tobin: Fire Breath, save 5 vs DC 13 FAILED, 22 fire (Tobin 21 -> 0)  [d20=5]"));
        t.check("breath is spent", cinder->breathReady(), false);
        cinder->startTurn(b);   // d6 = 3: not ready
        t.check("recharge 3", f.line(3), std::string("Cinder: Fire Breath recharge 3 not ready  [d6=3]"));
        cinder->startTurn(b);   // d6 = 6: ready
        t.check("recharge 6", cinder->breathReady(), true);
    });

    t.group("AI ties and initiative", [&] {
        Fixture f;
        Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
        addTo<Rogue>(f.heroes, "Lyra", 3);
        Goblin* snik = addTo<Goblin>(f.monsters, "Snik");
        Goblin* snak = addTo<Goblin>(f.monsters, "Snak");
        Battle& b = f.begin({2, 12, 5, 10, 8, 9, 9});
        b.takeTurn(*brienne);   // two attacks tie at priority 1: d2 = 2 picks Snak
        t.check("a d2 picks the second target", snak->isAlive() == false && snik->isAlive(), true);
        t.check("the tie roll is in the log", f.line(0),
                std::string("Brienne -> Snak: longsword 17 vs AC 15 HIT, 8 slashing (Snak 7 -> 0)  [d2=2 d20=12 1d8=5]"));

        t.check("enemiesOf: the living ones", b.enemiesOf(*brienne).size(), static_cast<size_t>(1));
        t.check("alliesOf includes me", b.alliesOf(*brienne).size(), static_cast<size_t>(2));
    });

    t.group("Battle::run", [&] {
        Fixture f;
        addTo<Fighter>(f.heroes, "Brienne", 3);
        addTo<Rogue>(f.heroes, "Lyra", 3);
        addTo<Goblin>(f.monsters, "Snik");
        // initiative: Brienne 10+1, Lyra 8+3, Snik 9+2: all 11, so DEX decides
        // Lyra (16), Snik (14), Brienne (12). Lyra hits Snik: 13 + 5, 1d6 2 + 3 + 2d6 (3, 4).
        Battle& b = f.begin({10, 8, 9, 13, 2, 3, 4});
        std::string winner = b.run();
        t.check("start", f.line(0), std::string("=== Heroes vs Monsters ==="));
        t.check("initiative ties: higher DEX first", f.line(1),
                std::string("Initiative: Lyra 11, Snik 11, Brienne 11  [d20=10 d20=8 d20=9]"));
        t.check("round", f.line(2), std::string("--- Round 1 ---"));
        t.check("victory", f.line(5), std::string("=== Heroes wins in round 1 ==="));
        t.check("run returns the winner", winner, std::string("Heroes"));
    });

    t.group("Team", [&] {
        Team team("Testers");
        t.check("an empty team is defeated", team.isDefeated(), true);
        Goblin* snik = addTo<Goblin>(team, "Snik");
        Goblin* snak = addTo<Goblin>(team, "Snak");
        t.check("members in order", team.members().at(1)->name(), std::string("Snak"));
        snik->takeDamage(99, DamageType::Fire);
        t.check("living skips the fallen", team.living().size(), static_cast<size_t>(1));
        t.check("contains", team.contains(*snak), true);
        Goblin stranger("Zed");
        t.check("doesn't contain a stranger", team.contains(stranger), false);
        std::ostringstream out;
        out << team;
        t.check("operator<<", out.str(),
                std::string("Testers\n  Snik       Goblin       0/7 HP  AC 15  (fallen)\n"
                            "  Snak       Goblin       7/7 HP  AC 15\n"));
    });

    t.group("Team files and portraits", [&] {
        auto [heroes, monsters] = loadTeams("teams/demo.txt");
        t.check("demo heroes", heroes.size(), 4);
        t.check("demo monsters", monsters.name(), std::string("The Bonepile"));
        t.checkThrows<std::runtime_error>("missing file throws", [] { loadTeams("teams/nope.txt"); });
        t.checkThrows<std::invalid_argument>("unknown kind throws",
                                             [] { makeCharacter("Dragon", "X", 1); });
        for (const std::string kind : {"Fighter", "Barbarian", "Rogue", "Wizard", "Cleric",
                                       "Goblin", "Skeleton", "Ogre", "Wyrmling"}) {
            auto c = makeCharacter(kind, "X", 1);
            bool ok = c->portrait().size() == 5;
            for (const std::string& line : c->portrait())
                ok = ok && line.size() == 12;
            t.expect(kind + " portrait is 5 x 12", ok, "wrong size");
        }
    });

    t.group("Seeded battles (the graded logs)", [&] {
        checkSeededLog(t, "teams/demo.txt", 1, "expected/demo_seed1.txt");
        checkSeededLog(t, "teams/demo.txt", 2, "expected/demo_seed2.txt");
        checkSeededLog(t, "teams/demo.txt", 3, "expected/demo_seed3.txt");
        checkSeededLog(t, "teams/dragon.txt", 1, "expected/dragon_seed1.txt");
        checkSeededLog(t, "teams/brawl.txt", 1, "expected/brawl_seed1.txt");
    });
}

void yours(TestReport& t) {
    t.group("Your tests", [&] {
        // TODO: at least 8 tests of your own, including 3 for your class. See the README.
        (void)t;
    });
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    return t.summary();
}
