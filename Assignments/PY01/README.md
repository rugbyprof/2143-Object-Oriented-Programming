<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: A01-PY01
name: A01-PY01
title: Battle Arena in Python
description: A small Python version of Party Battle with a dataclass, properties,
  class methods, and unit tests, checked against seeded battle logs
category: Assignments
date_due:
  month: 5
  day: 4
  year: 2027
  hour: 2359
```

</details>

# PY01: Battle Arena in Python

**Assigned:** Thu Apr 22 · **Due:** Tue May 4, 2027
**Submit:** a printed copy of your README in class on Tue May 4, **and** your code and README pushed to your repo by **11:59 p.m.** that day.

This is one of your four programming projects, so it counts the same way the others do. There's no Python on the final exam.

## Overview

You already wrote a battle in C++, in P02. Now you'll write a much smaller one in Python:

```bash
$ python3 main.py teams/heroes.txt teams/monsters.txt --seed 1
=== The Lantern Company vs The Bonepile ===
--- Round 1 ---
Brienne -> Snik: longsword 8 vs 15 MISS
Lyra -> Snik: shortsword 22 vs 15 HIT for 10 (7 -> 0)
Snik is down!
Tobin -> Rattles: mace 9 vs 13 MISS
Rattles -> Tobin: shortsword 14 vs 15 MISS
Grak -> Tobin: greatclub 13 vs 15 MISS
--- Round 2 ---
```

There are four classes, all in one file, and most of the functions are only a few lines long. The rules are easy on purpose. The point is to see how the ideas you know from C++ look in Python, and to write them **the way a Python programmer would**.

| In C++, you'd write                    | Here, you'll write                   |                       Lesson                        |
| :------------------------------------- | :----------------------------------- | :-------------------------------------------------: |
| A constructor, and `this->`            | `__init__`, and `self.`              | [1](../../Lectures/Python_OOP_Lessons/Lesson_01.md) |
| `static` data                          | A class attribute                    | [1](../../Lectures/Python_OOP_Lessons/Lesson_01.md) |
| `operator<<`, and `size()`             | `__str__`, `__repr__`, and `__len__` | [1](../../Lectures/Python_OOP_Lessons/Lesson_01.md) |
| Comments in a header                   | Docstrings, and `help()`             | [5](../../Lectures/Python_OOP_Lessons/Lesson_05.md) |
| `private` data, a getter, and a setter | `_hp`, and a property                | [3](../../Lectures/Python_OOP_Lessons/Lesson_03.md) |
| A static factory function              | `@classmethod`                       | [6](../../Lectures/Python_OOP_Lessons/Lesson_06.md) |
| A small struct with `==`               | `@dataclass`                         | [6](../../Lectures/Python_OOP_Lessons/Lesson_06.md) |

You don't need inheritance for this one. That's Lesson 2, and we'll get to it on May 4.

## The Files

| File                                                 | What it is                                                                    |
| :--------------------------------------------------- | :---------------------------------------------------------------------------- |
| [arena.py](./arena.py)                               | **You write this one.** Every function has a docstring that says what it does |
| [test_arena.py](./test_arena.py)                     | The tests. Add yours to the class at the bottom                               |
| [main.py](./main.py)                                 | Reads the team files and runs a battle. Don't change it                       |
| [dice.py](./dice.py)                                 | The dice, real and fake. Don't change it                                      |
| [teams/](./teams/)                                   | Team files. Add your own, `mine.txt`                                          |
| [expected/](./expected/)                             | Logs of three whole battles. Yours have to match them                         |
| [docs/README_TEMPLATE.md](./docs/README_TEMPLATE.md) | What to put in your README                                                    |

## Get Started

You need Python 3.9 or newer, and nothing else. Copy the whole folder to your repo, and run these from inside of it:

```bash
python3 --version             # on Windows, use python instead of python3
python3 -m unittest           # run the tests
```

At first, almost everything fails, because the functions aren't written yet. **The failing tests are your checklist.** It helps to look at one part at a time:

```bash
python3 -m unittest -f -k Part1      # only Part 1, and stop at the first problem
```

When you want to read the instructions for a class without all of the code, ask Python:

```bash
python3 -c "import arena; help(arena.Fighter)"
```

### Suggested schedule

Exam 3 is on April 29, and P03 is due on May 6, so don't leave this for the last weekend. [Worksheet 12](../W12/) is a warm-up for this project, with smaller classes. Do it first.

| By         | Have this done                                                                  |
| :--------- | :------------------------------------------------------------------------------ |
| Tue Apr 27 | Read `arena.py`, run the tests once, and read Lessons 1 and 5                   |
| Fri Apr 30 | Worksheet 12, with Lessons 3 and 6                                              |
| Sat May 1  | Parts 1 and 2                                                                   |
| Sun May 2  | Parts 3 and 4, and all three battle logs match                                  |
| Tue May 4  | Your tests, your team, and your README: printed for class, pushed by 11:59 p.m. |

## The Rules

- Two parties fight in rounds. Everybody in party A who's still standing takes a turn, in order. Then party B does the same.
- On a turn, a fighter attacks the enemy with the **lowest hp** who's still standing. In a tie, it's the one who comes first.
- To attack, roll a **d20** (a 20-sided die) and add the weapon's bonus. If the total is **at least** the target's armor, it's a hit.
- If it's a hit, roll the weapon's die and add the bonus again. That's the damage.
- A fighter with 0 hp is down, and is out of the battle.
- The battle ends when everybody in one party is down, even in the middle of a round.

**The order of the rolls matters.** With the same seed, everybody gets the same dice in the same order. If you roll for damage on a miss, every roll after that is different, and your log won't match.

## What to Write

The docstrings in `arena.py` have the details. This is the big picture, with the mistakes to watch out for.

### Part 1: `Weapon`

Make it a **frozen dataclass** with three fields. Python then writes `__init__`, `__repr__`, and `__eq__` for you, and nobody can change a weapon after it's made. Then write `from_text`, a class method, and `average`, a property.

- `from_text` returns `cls(...)`, and not `Weapon(...)`. There's a test for that.

### Part 2: `Fighter`

- **`hp` is a property.** The setter keeps it between 0 and `max_hp`, so the rule is in one place. `take_damage` and `heal` should go through it.
- Store the value in `self._hp`. If the getter returns `self.hp`, it calls itself forever.
- The setter needs `max_hp`, so set that first in `__init__`.
- `is_down` has no setter. It's always worked out from `hp`.
- `attack` **returns** its line. It doesn't print.

### Part 3: `Party`

- Make the list in `__init__`. If you make it in the class body, every party shares the same one.
- `members` gives out a tuple, so nobody outside can change your list.

### Part 4: `Battle`

- `Battle` is **given** its dice. That's why the tests can hand it fake ones.
- `run` returns a list of lines, and `main.py` prints them.
- `min(fighters, key=...)` does all of the work in `pick_target`. A `key` is a function, a lot like a lambda in C++.

When this part works, the three battle logs should match. To see the first difference, run one of them:

```bash
python3 -m unittest -k Seeded
```

### Part 5: Your team and your tests

1. Write `teams/mine.txt`, with at least three fighters, and run a battle with it.
2. Write **at least five tests** in `TestMine`. Test something that the provided tests don't. For example:
   - a weapon with a bonus of 0, or a d1
   - a fighter who's healed by 0
   - `max_rounds` of 0
   - two parties, and a fighter who's in both of them
   - whether `attack` works on something that isn't a `Fighter`

## What to Turn In

**1. A printed copy of your README**, handed in at class on Tue May 4. Print it from GitHub's rendered view (or any Markdown preview), not as raw text.

**2. Your whole `PY01` folder**, pushed to your repo by 11:59 p.m. that day, in your **Programs** folder: `your_repository/Programs/PY01`. It should have:

- `arena.py`, finished
- `test_arena.py`, with your tests at the bottom
- `teams/mine.txt`
- **your own `README.md`**, in place of this one, from [the template](./docs/README_TEMPLATE.md)

Leave out the `__pycache__` folder.

## Grading

| Part                     | Points  | What I look for                                                                          |
| :----------------------- | :-----: | :--------------------------------------------------------------------------------------- |
| `Weapon`                 |   10    | A frozen dataclass, `from_text`, and `average`                                           |
| `Fighter`                |   30    | The `hp` property, damage and healing, `attack`, and both kinds of text                  |
| `Party`                  |   15    | Its own list, no repeated names, `standing`, and `is_defeated`                           |
| `Battle`                 |   20    | The right order, stopping on time, and logs that match, with seeds you haven't seen, too |
| Your tests and your team |   10    | Five tests that would catch a real bug                                                   |
| README                   |   10    | Clear steps, test results, and your own answers                                          |
| Python style             |    5    | Properties and not `get_hp()`; `self` and `cls` where they belong; clear names           |
| **Total**                | **100** |                                                                                          |

| Problem                                              | Points off |
| :--------------------------------------------------- | :--------: |
| `import arena` doesn't work                          |  up to 50  |
| Changing `main.py`, `dice.py`, or the provided tests |     10     |
| Code outside of `Fighter` that changes `_hp`         |     5      |
| Printing from inside of `arena.py`                   |     5      |

You're responsible for understanding everything you turn in, and I may ask you to explain it.
