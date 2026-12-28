# W07 — Object Relationships & UML: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W07/W07-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. For the diagram in Question 11, put a photo or an image file in the same folder and link it.
5. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, March 23**. Work that isn't pushed isn't turned in.

---

## Part 1 — Three Relationships

### Question 1 — Name the relationship

Write **association**, **aggregation**, or **composition**.

| Pair | Relationship |
| :-- | :-- |
| A house and its rooms | ... |
| A team and its players | ... |
| A doctor and a patient's chart | ... |
| An order and the lines on it | ... |
| A playlist and its songs | ... |
| A person and a rental car | ... |

1. The question that separates aggregation from composition: ...
2. Which one is composition, and why the other isn't: ...

### Question 2 — Read it from the code

| `Restaurant` and… | Relationship |
| :-- | :-- |
| `Customer` | ... |
| `Kitchen` | ... |
| `Table` | ... |
| `Menu` | ... |
| `Waiter` | ... |
| `Inspector` | ... |

1. What the types of `menu_` and `inspector_` tell you: ...
2. How many of the Rule of Five functions it needs, and why: ...

### Question 3 — Trace the lifetimes

**It prints:** `...`

1. The part that shows composition, and the part that shows `Car` doesn't own its driver: ...
2. Why `car` is after the parts, but `~car` is before them: ...

### Question 4 — Copying the whole

**It prints:** `...`

**`Student` objects:** ... · **What `Course b = a;` copied:** ...

1. The member that stops `Restaurant r2 = r1;`, and what would happen to the tables and the waiters without it: ...

### Find the Error

| Case | Answer |
| :-- | :-- |
| A | What `course` holds: ... Who should own the guest: ... |
| B | What the second `push_back` did: ... One fix: ... |

---

## Part 2 — Card, Deck, Hand

### Question 5 — Who owns the cards?

1. Relationship: ... · Ranks add up to: ... · Deck's size: ...
2. `a.size()` ... · `b.size()` ... · Why `a` doesn't change: ...
3. Who owns the card before the call, and after: ...
4. The line that keeps a card from being in two places: ...

### Case C — Saving a few bytes

- What the pointer refers to when `deal` returns: ...
- The relationship they built, and the one the game needed: ...

---

## Part 3 — Delegation

### Question 6 — Write It: `Hand` and `Player`

```cpp
class Hand {

};

class Player {

};
```

1. Functions of `Player` that delegate: ... · Function of `Hand` that does: ...
2. Classes to change for a limit of 7, and why only there: ...

### Question 7 — Who should do it?

| Function | Class |
| :-- | :-- |
| `shuffle()` | ... |
| `isRed()` | ... |
| `dealRound()` | ... |
| `hasPair()` | ... |

1. The information you used to decide: ...

### Find the Error

| Case | Answer |
| :-- | :-- |
| D | How the card got past the limit: ... What `main` should call: ... What `cards()` should return: ... |
| E | Why it can't work: ... The relationship they wanted: ... The fixed line: ... |
| F | The line at the top: ... Why that's enough for a pointer: ... |

---

## Part 4 — Design a Small System

### Question 8 — The parking garage

1. Nouns that shouldn't be classes, and what they should be: ...

| Classes | Relationship | How many? | Your reason |
| :-- | :-- | :-- | :-- |
| `Garage` and `Level` | ... | ... | ... |
| `Level` and `Spot` | ... | ... | ... |
| `Spot` and `Car` | ... | ... | ... |

2. What `Garage::findSpot` asks, and what that class does next: ...
3. Two problems with one big `Garage` class: ...

---

## Part 5 — UML Class Diagrams

### Question 9 — Read a diagram

1. Destroyed along with a `Course`: ... · Live on: ...
2. No students? ... · No assignments? ... · Two advisors? ... · Change `title` from outside? ...
3. How the `Printer` and `Advisor` lines differ, and the code for each: ...

### Question 10 — Write It: from diagram to code

```cpp
class Course {

};
```

1. The part you can't see in the declaration, and the function that enforces it: ...

### Question 11 — From code to diagram

**Your diagram:** (link your image here)

1. Why there are no hollow diamonds: ...
2. The new `Team` line: diamond ... · the end it touches ... · numbers ...

### Case G — What's wrong with this picture?

**What it really says, and the fix:** ...

---

## Part 6 — Short Answer

1. **Composition and aggregation**, with your own example:
   ...

2. **When a raw pointer is the right member**, and what you have to be sure of:
   ...

3. **Why `player.total()` is better** than a loop in `main`:
   ...
