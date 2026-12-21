<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: P02
name: P02
title: Party Battle — Heroes, Monsters, and Polymorphism
description: A four-level character hierarchy (abstract bases, virtual and pure virtual
  functions, overriding that extends the base), teams that own their members, and
  a Battle class graded by seeded, reproducible battle logs
category: Assignments
date_due:
  month: 4
  day: 15
  year: 2027
  hour: 2359
```

</details>


# P02 — Party Battle: Heroes, Monsters, and Polymorphism

**Assigned:** Thu Apr 1 · **Due:** Thu Apr 15, 2027
**Submit:** a printed copy of your README in class on Thu Apr 15, **and** your code and README pushed to your repo by **11:59 p.m.** that day.

## Overview

A party of heroes fights a band of monsters, turn by turn, with dice:

```text
$ ./build/battle teams/demo.txt --seed 1
Seed: 1
=== The Lantern Company vs The Bonepile ===
Initiative: Lyra 23, Mog 19, Clatter 16, Snik 14, Tobin 9, Seraphine 7, Brienne 7, Rattles 6, Grak 1  [d20=6 ...]
--- Round 1 ---
Lyra -> Snik: shortsword 14 vs AC 15 MISS  [d5=3 d20=9]
Mog -> Lyra: greatclub 23 vs AC 14 HIT, 18 bludgeoning (Lyra 24 -> 6)  [d4=2 d20=17 2d8=14]
Clatter -> Brienne: shortsword 7 vs AC 16 MISS  [d4=1 d20=3]
Snik -> Lyra: scimitar 7 vs AC 14 MISS  [d4=2 d20=3]
Tobin -> Lyra: Cure Wounds heals 8 (Lyra 6 -> 14)  [1d8=5]
Seraphine -> Rattles: Burning Hands, save 7 vs DC 13 FAILED, 8 fire (Rattles 13 -> 5)  [3d6=8 d20=5]
...
```

Under the dice is the point of this program: **ten character classes in one hierarchy**, and a `Battle` that runs them all without ever asking what type anything is. A Wizard's turn and an Ogre's turn look completely different, and every difference comes from a virtual function.

```text
                         Character                      abstract
             ┌───────────────┴────────────────┐
           Hero                            Monster          abstract
     ┌───────┴────────┐          ┌───────┬────┴────┬──────────┐
  Martial           Caster     Goblin Skeleton    Ogre    Wyrmling
 ┌───┼─────┐       ┌───┴───┐
Fighter Barbarian Rogue  Wizard Cleric                  + YOUR class
```

You'll write the shared rules once, near the top, and the special abilities at the bottom, then add a class of your own design.

The rules are a small, simplified slice of the System Reference Document 5.1, the open rule set behind many tabletop fantasy role-playing games (see [Credits](#credits)). You don't need to know the game. Everything you need is in this README and the headers.

**OOP ideas in this program:** inheritance hierarchies four levels deep, abstract classes and pure virtual functions, overriding that **extends** the base version (calling it) versus overriding that **replaces** it, `protected` members, virtual destructors, polymorphic containers (`vector<unique_ptr<Character>>`) and object slicing, composition (a Martial hero **has a** `Weapon`; a `Team` **has** characters), move-only types, the Observer pattern (views), and dependency injection (`Dice&`, `Controller`), which is what makes a random game testable.

---

## Project Structure

Every header is provided and documented. Each class's header lists its **ADDED COMPONENTS**, the members it adds or overrides, with the rules and the **order of its dice rolls**. The `.cpp` files have the functions you write marked `TODO`.

```
P02/
├── README.md                 ← these instructions (replace with YOUR README; see "What to Submit")
├── CMakeLists.txt            ← provided (downloads FTXUI the first time you configure)
├── teams/                    ← team files: demo.txt, dragon.txt, brawl.txt (+ yours)
├── expected/                 ← the instructor's logs for fixed seeds (the graded output)
└── src/
    ├── main.cpp              ← provided, do not modify
    ├── Abilities.h  Weapon.h  Action.h  Event.h       ← provided: small data types
    ├── Dice.h/.cpp           ← provided: RandomDice (seeded) and ScriptedDice (tests)
    ├── Character.h/.cpp      ← YOU: Part 1
    ├── Hero  Martial  Caster  Monster   .h/.cpp       ← YOU: Part 2
    ├── Fighter  Goblin       .h/.cpp    ← provided, COMPLETE: read these first
    ├── Barbarian  Rogue  Wizard  Cleric               ← YOU: Part 3 (heroes)
    ├── Skeleton  Ogre  Wyrmling                       ← YOU: Part 3 (monsters)
    ├── Team.h/.cpp           ← YOU: Part 4
    ├── Battle.h/.cpp         ← YOU: Part 5
    ├── Controller.h/.cpp     ← provided: AI, human (keyboard), scripted (tests)
    ├── BattleView.h  LogView.h/.cpp  ArenaView.h/.cpp ← provided: the log and the FTXUI arena
    ├── TeamFile.h/.cpp       ← provided; YOU add one line for your class (Part 6)
    ├── Game.h/.cpp           ← provided: options and setup
    ├── Test.h  Tests.h       ← provided: the test harness
    └── Tests.cpp             ← provided tests; YOU add yours in yours()
```

---

## Build, Run, Test

Run these from the `P02/` folder:

```bash
cmake -S . -B build                       # configure, once (Windows MSYS2: add -G Ninja)
cmake --build build                       # build, every time you change code
./build/battle --test                     # run the unit tests
./build/battle teams/demo.txt --seed 1    # one battle, as a log
```

On Windows, run `.\build\battle.exe`.

The first `cmake -S . -B build` downloads **FTXUI**, a small terminal-graphics library, from GitHub. That needs an internet connection and takes about a minute. After that, it builds offline. If you delete `build/`, it downloads again.

**The starter builds and runs.** `--test` runs, and most tests fail: **the failing tests are your checklist.** A battle prints only `Seed: 1` until you write `Battle::run` (Part 5).

> Run `--test` from the `P02/` folder. Some tests read `teams/` and `expected/` by relative paths.

### All the ways to run it

| Command                                               | What happens                                                        |
| ----------------------------------------------------- | ------------------------------------------------------------------- |
| `./build/battle teams/demo.txt`                       | AI vs. AI, as a log, with a random seed (printed on the first line) |
| `./build/battle teams/demo.txt --seed 7`              | the same battle every time, on every computer                       |
| `./build/battle teams/demo.txt --rounds 5`            | stop after 5 rounds (a draw if both teams are standing; default 20) |
| `./build/battle teams/demo.txt --animate`             | watch it in the arena view (below)                                  |
| `./build/battle teams/demo.txt --animate --speed 300` | faster: 300 ms per frame (default 800)                              |
| `./build/battle teams/demo.txt --play`                | **you** choose the first team's actions; the AI runs the monsters   |
| `./build/battle teams/demo.txt --play --hotseat`      | two players, one keyboard: each controls a team                     |
| `./build/battle --test`                               | the unit tests                                                      |

### The arena view

`--animate` and `--play` draw each event with FTXUI: who acted, on whom, what happened, and everyone's hit points. The battle is exactly the same as the log, with the same seed and the same rolls. Only the view changes.

```text
╭──────────────────────────────────────────────────────────────────────────────╮
│ ROUND 1                                The Lantern Company  vs  The Bonepile │
│                                                                              │
│╭ Mog ─────────────────╮                              ╭ Lyra ────────────────╮│
││   .-""-.             │                              │    .--.              ││
││  ( O  O ) _          │                              │   (-_-)  /           ││
││  /|####|\/           │          greatclub           │  /|\ /|\/            ││
││   |####|/            │         ═══════════▶         │   |   |              ││
││   /    \             │             HIT              │   /   \              ││
│╰──────────────────────╯                              ╰──────────────────────╯│
│ Ogre · AC 11                                          Rogue · AC 14          │
│HP ████████ 59/59                                     HP ██       6/24        │
│                                                                              │
│Mog -> Lyra: greatclub 23 vs AC 14 HIT, 18 bludgeoning (Lyra 24 -> 6)  [d4=2  │
│d20=17 2d8=14]                                                                │
├──────────────────────────────────────┬───────────────────────────────────────┤
│The Lantern Company                   │The Bonepile                           │
│Brienne    Fighter   HP ██████ 28/28  │Rattles    Skeleton  HP ██████ 13/13   │
│Lyra       Rogue     HP █▍     6/24   │Clatter    Skeleton  HP ██████ 13/13   │
│Seraphine  Wizard    HP ██████ 17/17  │Snik       Goblin    HP ██████ 7/7     │
│Tobin      Cleric    HP ██████ 21/21  │Grak       Ogre      HP ██████ 59/59   │
│                                      │Mog        Ogre      HP ██████ 59/59   │
╰──────────────────────────────────────┴───────────────────────────────────────╯
```

You don't write any FTXUI code. `ArenaView.cpp` is short and commented if you're curious. On Windows, use Windows Terminal (or VS Code's terminal) so the box characters show; in the old `cmd` window, run `chcp 65001` first.

### Suggested schedule

| By         | Have done                                                                     |
| ---------- | ----------------------------------------------------------------------------- |
| Tue Apr 6  | Parts 1 and 2: the formula, damage, healing, attack, and hit point tests pass |
| Thu Apr 8  | Parts 3 and 4: every class's tests pass; `Team` tests pass                    |
| Tue Apr 13 | Part 5: `Battle`; **every seeded log matches**                                |
| Thu Apr 15 | Part 6 (your class), your tests, your README printed and pushed               |

Two weeks is enough, because most functions are a few lines, but not if you start on Apr 12.

---

## The Rules in One Page

Every character has six **ability scores** (STR, DEX, CON, INT, WIS, CHA), usually 8 to 19. Most rules use the score's **modifier**: 10 or 11 is +0, each 2 points above is +1, each 2 below is −1.

| Rule                       | Formula                                                                       | Example                                             |
| -------------------------- | ----------------------------------------------------------------------------- | --------------------------------------------------- |
| Ability modifier           | ⌊(score − 10) / 2⌋                                                            | 16 → +3 · 9 → **−1** · 8 → −1                       |
| Proficiency bonus (heroes) | 2 + (level − 1) / 4                                                           | levels 1–4: +2 · level 5: +3                        |
| Hero hit points            | level 1: hit die + CON mod; each level after: hit die / 2 + 1 + CON mod       | Fighter (d10, CON +2), level 3: 12 + 8 + 8 = **28** |
| Attack                     | d20 + attack bonus ≥ target's armor class (AC) → hit                          | 13 + 5 = 18 vs AC 15: hit                           |
| Natural 20                 | **critical hit**: always hits, and **double the damage dice** (not the bonus) | 1d8 + 3 becomes 2d8 + 3                             |
| Natural 1                  | always misses                                                                 |                                                     |
| Saving throw               | the target rolls d20 + its modifier ≥ the DC → saved                          | DEX save 7 vs DC 13: failed                         |
| Spell save DC              | 8 + proficiency + casting modifier                                            | Wizard 3 (INT 16): 8 + 2 + 3 = **13**               |
| Initiative                 | d20 + DEX mod, rolled once per battle; highest goes first                     |                                                     |

Damage has a **type**: slashing, piercing, and bludgeoning are *physical*; fire and radiant aren't. Some characters take half from a type (resistance) or double (vulnerability).

---

## How Grading Works: Seeded Logs

A battle is random, so how can it be graded? **Every random number comes from one `Dice` object**, and `RandomDice(seed)` produces the same numbers in the same order on every computer. If your code makes the same decisions and rolls the same dice **in the same order** as the instructor's, your log is identical, line for line. The folder `expected/` has the instructor's logs for five seeds, and `--test` compares yours with them. The grader runs more seeds you haven't seen.

Every line of the log ends with the rolls behind it:

```text
Lyra -> Mog: shortsword 20 vs AC 11 HIT, 13 piercing (Mog 50 -> 37)  [d2=2 d20=15 1d6=4 2d6=6]
```

Read it as: two enemies were left, so the AI rolled a d2 to choose between two equally good attacks (2: the second, Mog). Lyra rolled 15 on the d20, +5, for 20 against Mog's AC 11: a hit. Then 1d6 = 4 for the shortsword and 2d6 = 6 for Sneak Attack. 4 + 3 (DEX) + 6 = 13 damage.

So **the order of the rolls is part of the specification.** Each header states it, for example `Rolls, in order: d20; [if hit] damage dice; [if hit and extraD6] the d6s.` If you roll damage before checking for a hit, or roll a die you didn't need, every roll after it shifts, and the rest of the battle is different. When a seeded test fails, it shows the first line that differs:

```text
FAIL teams/demo.txt --seed 1 matches expected/demo_seed1.txt: first difference at line 13
     expected: Brienne -> Mog: longsword 18 vs AC 11 HIT, 9 slashing (Mog 59 -> 50)  [d5=5 d20=13 1d8=6]
     yours:    Brienne -> Mog: longsword 18 vs AC 11 HIT, 6 slashing (Mog 59 -> 53)  [d5=5 d20=13 1d8=6]
```

Same rolls, less damage: the damage bonus is missing. Compare the brackets first. If the rolls are the same, the arithmetic is wrong. If they differ, a roll is missing, extra, or out of order. To see the whole log side by side:

```bash
./build/battle teams/demo.txt --seed 1 > mine.txt
diff mine.txt expected/demo_seed1.txt        # Windows PowerShell: fc.exe mine.txt expected\demo_seed1.txt
```

### How the AI decides

Each character's `actions()` returns a list of `Action`s: a label, a **priority**, and a function to run (a lambda). The AI (`AIController`, provided) takes the highest priority. If several actions tie, it rolls a die with that many sides to pick one, in list order. That's the `d2=2` above. If one action has the highest priority alone, it rolls nothing. **So your `actions()` must list the same actions, in the same order, with the same priorities as the header says.** The order is part of the specification too.

The priorities are why a Barbarian always rages first (5), a hurt Fighter uses Second Wind (4), and a Wizard prefers Burning Hands (2) to Fire Bolt (1) while slots and targets last.

---

## Part 1 — `Character` (implement the TODOs in `Character.cpp`)

Read `Character.h` from top to bottom first. Then:

- **`abilityModifier(score)`**: ⌊(score − 10) / 2⌋. Watch the trap: in C++, `(9 - 10) / 2` is `0`, because integer division **truncates toward zero**. The rule needs −1. There's a test for 9.
- **`takeDamage(amount, type)`**: lose `amount` hit points, never below 0. It's **virtual**, so a derived class can adjust the amount first and then call this version.
- **`heal(amount)`**: gain hit points up to `maxHp`, and return how many were actually restored. The fallen (hp 0) can't be healed. It's **not** virtual: no class heals differently.
- **`attack(...)`**: the one attack function every weapon, spell attack, and claw uses. The header lists the steps. Two details matter: a critical is `d20 >= critRange()`, a **virtual** call (so the Ogre can change it without touching `attack`), and you report **one** Attack event and then a Fall event if the target dropped.
- **`saveAttack(...)`**: an effect every target must save against. Roll the damage **once**, then each target saves.

`attack` and `saveAttack` are `protected`: only characters attack. They fill in an `Event` and call `battle.report(e)`. They never print. `LogView` turns the event into text, so every log has exactly the same format. Look at the provided `healTarget` and `announce` for the pattern.

## Part 2 — The middle of the hierarchy: `Hero`, `Martial`, `Caster`, `Monster`

These four classes are **abstract**: none provides `kind()` or `portrait()`. Each adds what all of its children share.

| Class     | Adds                                           | You write                                                                                                      |
| --------- | ---------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| `Hero`    | a level (1–5), a hit die, proficiency          | `proficiency()`; the constructor checks the level (throw `std::invalid_argument`) and sets hp with the formula |
| `Martial` | a `Weapon` (composition: **has a**)            | `attackBonus()`, `damageBonus()`, `weaponAttack()`, `actions()`: one attack per living enemy                   |
| `Caster`  | a casting ability and spell slots              | slots start at level + 1, `useSlot()`, `spellSaveDC()`, `spellAttackBonus()`                                   |
| `Monster` | a stat block: AC, weapon, to-hit, damage bonus | `armorClass()`, `weaponAttack()`, `actions()`                                                                  |

`Martial::damageBonus()` and `extraD6()` are **virtual hooks**. `weaponAttack` calls them, so a derived class changes the damage by overriding a hook, not by rewriting the attack. Barbarian overrides `damageBonus`; Rogue overrides `extraD6`.

## Part 3 — The ten classes

Read **`Fighter`** and **`Goblin`**. They're complete, and every other class follows one of them. Notice how `Fighter::actions` **extends** `Martial::actions`:

```cpp
std::vector<Action> Fighter::actions(Battle& battle) {
    std::vector<Action> list = Martial::actions(battle);   // everything a Martial can do...
    if (!secondWindUsed_ && hp() <= maxHp() / 2)
        list.push_back({"Second Wind (...)", 4, [this](Battle& b) { secondWind(b); }});
    return list;                                            // ...plus what only a Fighter can
}
```

Each header lists the class's stat block and its **ADDED COMPONENTS**. In short:

| Class                | Base    | What's special                                                       | Overrides                                                                |
| -------------------- | ------- | -------------------------------------------------------------------- | ------------------------------------------------------------------------ |
| Fighter *(provided)* | Martial | Second Wind: heal 1d10 + level, once, when at half hp or below       | `actions` (extends)                                                      |
| Barbarian            | Martial | Rage: +2 damage, half damage from physical types                     | `armorClass`, `damageBonus`, `takeDamage` (extends), `actions` (extends) |
| Rogue                | Martial | Sneak Attack: extra d6s while an ally stands                         | `armorClass`, `extraD6`                                                  |
| Wizard               | Caster  | Fire Bolt (spell attack); Burning Hands (up to 3 targets, DEX save)  | `armorClass`, `actions`                                                  |
| Cleric               | Caster  | Mace; Sacred Flame (DEX save or nothing); Cure Wounds (heal an ally) | `armorClass`, `actions`                                                  |
| Goblin *(provided)*  | Monster | nothing beyond its stat block                                        | only what it must                                                        |
| Skeleton             | Monster | double damage from bludgeoning                                       | `takeDamage` (extends)                                                   |
| Ogre                 | Monster | Brutal: critical hits on 19 or 20                                    | `critRange`                                                              |
| Wyrmling             | Monster | Fire Breath: every enemy, recharges on a d6 roll of 5–6              | `startTurn`, `actions` (extends)                                         |

**Overriding `takeDamage`: extend, don't replace.** Barbarian and Skeleton change the *amount*, then call `Character::takeDamage(amount, type)` to do the actual subtracting. They can't set `hp_` themselves: it's `private` to `Character`. That's on purpose. Only one function is allowed to change hit points, so the "never below 0" rule lives in one place.

> Why does the Barbarian halve the damage *inside* `takeDamage`, while the Attack event reports the damage *rolled*? Look at a raging Barbarian's log line: `amount` says 8, but hp drops by 4. The event's `hpBefore`/`hpAfter` show what really happened.

The **portraits** are provided: 5 lines of exactly 12 characters, shown in the arena view. There's a test that checks the size.

## Part 4 — `Team` (implement the TODOs in `Team.cpp`)

A `Team` **owns** its characters in a `std::vector<std::unique_ptr<Character>>`:

- **Pointers**, because the characters are different types. A `vector<Character>` can't hold them: `Character` is abstract. Even if it weren't, copying a `Barbarian` into a `Character`-sized slot would **slice** it, cutting off the Barbarian parts, so it would lose its rage and its `takeDamage` override.
- **`unique_ptr`**, so each character is deleted exactly once, when the team is destroyed. `Character`'s destructor is **virtual**, so deleting a `Barbarian` through a `Character*` runs the right destructor.
- A `Team` can't be copied (`unique_ptr` can't), only **moved**. That's why `Battle`'s constructor takes `Team a` and moves it in.

Everything that hands characters *out* (`members()`, `living()`) returns plain `Character*`. Those let other code use a character without owning it. Write `members`, `living`, `isDefeated` (an empty team counts as defeated), `contains` (compare addresses: is this *exact* object a member?), and `operator<<` (the format is in `Team.h`).

## Part 5 — `Battle` (implement the TODOs in `Battle.cpp`)

`Battle::run` is the game loop, and the header spells it out step by step. The pieces:

- **`enemiesOf(c)` / `alliesOf(c)`**: the *living* members of the other team, or of `c`'s own team (`c` included), in team order. The provided `teamOf` and `otherTeam` find the teams.
- **`rollInitiative()`**: every living character, team A first, rolls d20 + `initiativeBonus()`. Sort highest first; ties go to the higher DEX **score**; if still tied, keep the original order. Use `std::stable_sort` with a lambda. (Plain `std::sort` may reorder ties differently on different compilers, and then your log won't match.)
- **`takeTurn(c)`**: `c.startTurn(*this)`, then `c.actions(*this)`, then ask **c's team's controller** to choose one, and run it: `actions[pick].run(*this)`.
- **`run(maxRounds)`**: Start, initiative, then rounds. Stop the moment a team is defeated, even in the middle of a round. Skip the fallen. Report Victory or Draw.

Notice what `Battle` *doesn't* do: there's no `if (kind == "Wizard")` anywhere. Wyrmling's recharge happens because `startTurn` is virtual; Burning Hands happens because `actions` is virtual. `Battle` also doesn't know whether a human, the AI, or a test is choosing (`Controller`), or whether anyone is watching as text or pictures (`BattleView`). Each of those is handed to it from outside, so swapping it doesn't change `Battle`.

When Part 5 is done, **all five seeded logs should match**. If they don't, see [How Grading Works](#how-grading-works-seeded-logs).

## Part 6 — Your Own Class

Design and write one new class, from scratch, in its own `.h` and `.cpp`. Pick a hero or a monster, perhaps from a fantasy game, book, or myth (keep the name generic: "Ranger", not a specific character), or invent one. It must:

1. **Derive** from `Martial`, `Caster`, `Monster`, or `Hero`. Your choice is part of the design; explain it in your README.
2. Add **at least one data member** and **one new `Action`** with a priority, the way Fighter adds Second Wind.
3. **Override at least one virtual function** besides `kind`, `armorClass`, `actions`, and `portrait`: `takeDamage`, `startTurn`, `critRange`, `damageBonus`, `extraD6`, or `saveBonus`.
4. Have a **header comment like the provided ones**: stat block, ADDED COMPONENTS, AI priorities, and the order of its dice rolls.
5. Have a **portrait**: 5 lines × 12 characters.
6. Be added to **`makeCharacter`** in `TeamFile.cpp` (one `#include`, one `if`).
7. Appear in a team file you write, **`teams/mine.txt`**, and fight in it.

Some ideas: a **Ranger** who marks one enemy and adds a d6 against it; a **Monk** who makes two weaker attacks; a **Paladin** with a pool of healing; a **Troll** that regenerates hp in `startTurn` unless it took fire damage; a **Zombie** that might drop to 1 hp instead of 0 (a CON save); a **Wolf** that hits harder while a packmate stands.

Your class doesn't change the provided logs: none of the provided team files uses it. Don't change anything else that would change them (the log format, the provided classes' rules).

---

## Testing

`./build/battle --test` runs every test in `Tests.cpp`. Three kinds are provided:

- **Formula tests** check a value worked out by hand: `abilityModifier(9)` is −1; a level-3 Fighter has 28 hp.
- **Scripted-dice tests** set up a tiny battle with `ScriptedDice`, which returns the numbers the test chooses, so the result is exact:

  ```cpp
  Fixture f;
  Fighter* brienne = addTo<Fighter>(f.heroes, "Brienne", 3);
  addTo<Goblin>(f.monsters, "Snik");
  Battle& b = f.begin({12, 5});   // the d20 is 12, the 1d8 is 5
  b.takeTurn(*brienne);
  t.check("hit", f.line(0), std::string("Brienne -> Snik: longsword 17 vs AC 15 HIT, 8 slashing (Snik 7 -> 0)  [d20=12 1d8=5]"));
  ```

  This works because `Battle` takes a `Dice&` and doesn't care which kind. The test **injects** the dice it wants. The same idea is behind `Controller` and `BattleView`.
- **Seeded-log tests** run whole battles and compare them with `expected/`.

**Write at least 8 tests of your own** in `yours()`, including **at least 3 for your class** (with `ScriptedDice`: its new action, its override, and its hit points or AC). Cover at least:

- `abilityModifier` for a score you choose below 8 and one above 16
- a Barbarian who has *not* raged taking full physical damage, and a raging Barbarian taking full **fire** damage
- `heal` on a character at full hp (returns 0)
- something `Team` or `Battle` must get right that isn't already tested, for example a draw with `run(1)`, or `enemiesOf` after an enemy falls

---

## What to Submit

### 1. Code: pushed to your repo by 11:59 p.m. Thu Apr 15

Your whole `P02` folder, with every `TODO` written, your class's `.h` and `.cpp`, `teams/mine.txt`, and your tests. Don't commit `build/`.

### 2. Your README: printed and handed in at class Thu Apr 15, and pushed

Replace this file (`P02/README.md` in your repo) with **your own** README, following [`docs/README_TEMPLATE.md`](docs/README_TEMPLATE.md). These instructions stay in the course repo. Your README must include:

- **Build and run instructions** that a classmate could follow on a fresh machine
- **Your class:** its stat block and rules, why you chose its base class, and a log excerpt of it in action
- **The output of `./build/battle --test`** (the summary line at minimum)
- **Discussion:** your answers to the questions in the template, in your own words
- **Known problems:** anything that doesn't work, honestly stated

Print it from GitHub's rendered view (or any Markdown preview), not as raw text.

---

## Rubric

> _The program must build. If it doesn't, it's graded as a failure._

| Category                           | Points  | Details                                                                                                                     |
| ---------------------------------- | ------- | --------------------------------------------------------------------------------------------------------------------------- |
| **Builds clean**                   | 5       | No errors, no warnings                                                                                                      |
| **Character**                      | 15      | Modifier (negative scores too), damage, healing, `attack` and `saveAttack` with the right events and roll order             |
| **Hero, Martial, Caster, Monster** | 10      | Level check, hp formula, bonuses, slots, `actions`                                                                          |
| **The seven classes**              | 15      | Every rule and priority in the headers; overrides that extend call the base version                                         |
| **Team**                           | 5       | Ownership, `living`, `isDefeated`, `contains`, `operator<<`                                                                 |
| **Battle**                         | 15      | Initiative (ties!), turns, stopping mid-round, Victory and Draw; **seeded logs match, including the grader's hidden seeds** |
| **Your class**                     | 15      | All seven requirements in Part 6; a design that uses the hierarchy well                                                     |
| **Your tests**                     | 5       | At least 8, 3 for your class, covering the list above                                                                       |
| **README**                         | 10      | Printed in class and pushed; instructions, your class, test output, thoughtful discussion                                   |
| **Code quality**                   | 5       | `override` on every override, `const` where it belongs, no dead code, consistent style                                      |
| **Total**                          | **100** |                                                                                                                             |

### Deductions

| Issue                                                                                 | Penalty            |
| ------------------------------------------------------------------------------------- | ------------------ |
| Checking a character's type (`kind() == "..."`, `dynamic_cast`) in `Battle` or `Team` | −10                |
| An override of `takeDamage` that changes hp without calling the base version          | −5                 |
| A missing `override` keyword                                                          | −2 each, up to −10 |
| Printing from character code instead of reporting events                              | −5                 |
| Changing a provided file you were told not to modify, or the log format               | −10                |
| Does not build on the grader's machine                                                | up to −50          |

---

## Credits

This work includes material taken from the System Reference Document 5.1 ("SRD 5.1") by Wizards of the Coast LLC and available at <https://dnd.wizards.com/resources/systems-reference-document>. The SRD 5.1 is licensed under the Creative Commons Attribution 4.0 International License available at <https://creativecommons.org/licenses/by/4.0/legalcode>.

The rules here are simplified, and some are this game's own: the Ogre's Brutal critical, spell slots as level + 1, and the Rogue's Sneak Attack condition. The arena view uses [FTXUI](https://github.com/ArthurSonzogni/FTXUI) (MIT License).
