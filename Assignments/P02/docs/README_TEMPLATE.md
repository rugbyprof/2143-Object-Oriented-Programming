# P02 — Party Battle

**Name:** Your Name · **Course:** CMPS 2143 · **Date:** Thu Apr 15, 2027

> Replace every *italic* line with your own writing, then delete these quote lines.
> Print this from GitHub's rendered view and hand it in at class on the due date.

## Overview

*Two or three sentences: what `battle` does, in your own words.*

## Build and Run

*Exact commands to configure, build, run, and test, for your operating system. Assume the reader has just cloned your repo and has a compiler, CMake, and an internet connection (for FTXUI).*

```bash
cmake -S . -B build
cmake --build build
./build/battle teams/mine.txt --seed 1
./build/battle --test
```

## My Class: *Name*

*Its stat block, written like the provided headers: base class, ability scores, hit die or hp, armor class, weapon.*

**Added components:** *each data member and override, one line each: what it does and why.*

**AI priorities and rolls:** *each Action it adds, its priority, and its dice rolls in order.*

**Why this base class?** *Why `Martial`, `Caster`, `Monster`, or `Hero`? What did it give you for free? What would have been harder from a different base?*

```text
   paste your portrait here (5 lines x 12 characters)
```

### In action

*The command you ran (with `teams/mine.txt` and a seed), and a log excerpt where your class uses its new action and its override. Below it, explain one of those lines: every number, and every roll in the brackets.*

```text
$ ./build/battle teams/mine.txt --seed ...
...
```

## Test Results

```text
paste the output of ./build/battle --test here (at least the summary line)
```

*List the tests you wrote, one line each: what each one checks and why it matters. Mark the three (or more) for your class.*

## Discussion

Answer in your own words. A short paragraph each is plenty. Use code from *your* program where it helps.

1. **Slicing.** `Team` stores `vector<unique_ptr<Character>>`. Why can't it be `vector<Character>`? Suppose `Character` weren't abstract and you pushed a raging `Barbarian` into a `vector<Character>`. What would the copy have lost, and what would `takeDamage` do?
2. **Extending vs. replacing.** `Barbarian::takeDamage` ends with `Character::takeDamage(amount, type)`. What happens if you write `takeDamage(amount, type)` there instead, without the `Character::`? Why can't the Barbarian just set `hp_` itself, and why is that a good thing?
3. **Virtual or not?** `takeDamage` and `critRange` are virtual; `heal` and `attack` are not. Explain how the Ogre changes what `attack()` does without overriding `attack`. What would happen to the Ogre if `critRange` were *not* virtual?
4. **Abstract classes.** Which five classes are abstract, and what makes each one abstract? What does the compiler say if you write `Hero h("Nobody", 1, Abilities{}, 8);` (try it, then delete it)? Why is that error useful?
5. **Dependency injection.** `Battle` takes a `Dice&` instead of making its own random engine. Explain how that makes the scripted-dice tests possible. Name the two other things `Battle` is handed from outside instead of creating, and what each one lets you swap.
6. **The diamond.** A Paladin fights with a sword *and* casts spells. Why not write `class Paladin : public Martial, public Caster`? Draw the hierarchy. How many `Hero` parts, and how many `hp_` values, would one Paladin have? How would you design a fighting spellcaster instead?
7. **Adding your class.** List every file you touched to add your class, and what you changed in each. Which of those edits would a *registry* of class names (P03's Factory) remove? Why does that matter as the number of classes grows?
8. **Roll order.** Give an example of a change to *your* code that wouldn't change any damage formula but would still make every seeded log differ after some line. Why does the order of the rolls matter so much?

## Known Problems

*Anything that doesn't work, or works only partly. "None" is fine if it's true.*
