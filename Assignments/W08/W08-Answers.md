# W08 — Inheritance: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W08/W08-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. For the diagram in Question 10, put a photo or an image file in the same folder and link it.
5. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, April 6**. Work that isn't pushed isn't turned in.

---

## Part 1 — Is-a and Has-a

### Question 1 — Is-a or has-a?

| Pair | is-a or has-a |
| :-- | :-- |
| A truck and a vehicle | ... |
| A truck and an engine | ... |
| A savings account and an account | ... |
| A library and its books | ... |
| A `Date` and the month in it | ... |
| A graduate student and a student | ... |

1. What `main` can now do to a `Stack`: ...
2. The relationship and the member they should use: ...

### Question 2 — Who can use what?

| Inside a function of `Manager` | Compiles? (y / n) |
| :-- | :-- |
| `name()` | ... |
| `name_` | ... |
| `rate()` | ... |
| `rate_` | ... |

| In `main` | Compiles? (y / n) |
| :-- | :-- |
| `m.name()` | ... |
| `m.rate()` | ... |
| `e.bonus()` | ... |
| `Employee& r = m;` | ... |
| `Manager& s = e;` | ... |

1. Data members in a `Manager`: ... · The ones its own functions can use by name: ...
2. What's true about "private members aren't inherited," and what's not: ...
3. Why `Employee& r = m;` makes sense, but not `Manager& s = e;`: ...

### Find the Error

| Case | Answer |
| :-- | :-- |
| A | The missing word: ... What you get without it: ... |
| B | What can go wrong: ... The class that can't keep its promise: ... Where `balance_` should go, and how to change it: ... |

---

## Part 2 — Building and Destroying

### Question 3 — Trace the lifetimes

**It prints:** `...`

1. `Truck`'s members ... · `Vehicle`'s constructor body ... · `Truck`'s constructor body ... · `Vehicle`'s members ...
2. Why the base is built first and destroyed last: ...

### Case C — Doesn't compile

**What the other two errors are about:** ...

```cpp

```

### Question 4 — Write It: a derived class

```cpp
class SavingsAccount : public Account {

};
```

1. Why you can't use `balance_`, and what you used: ...
2. Balance: ... · Functions `main` can call that you didn't write: ...

### Question 5 — Why inherit?

1. What goes wrong when a rule changes: ...
2. Your `SavingsAccount`? ... · The classmate's class? ...

---

## Part 3 — Overriding and Virtual Functions

### Question 6 — Is it an override?

| In the derived class | y / n | If not, why not? |
| :-- | :-- | :-- |
| `void draw() const;` | ... | ... |
| `void draw();` | ... | ... |
| `void move(int x, int y);` | ... | ... |
| `void move(int dx, int dy, int dz);` | ... | ... |
| `void hide();` | ... | ... |

1. The ones that won't compile with `override`: ... · Why that's good news: ...

### Question 7 — Which version runs?

| Code | Prints |
| :-- | :-- |
| `d.name(); d.speak();` | ... |
| `a.name(); a.speak();` | ... |
| `d.intro();` | ... |
| `p.name(); p.speak();` | ... |
| `q->intro();` | ... |

1. How `intro` can make a dog say "woof": ...
2. What happens with just `speak();`: ...

### Question 8 — Write It: two overrides

```cpp
// add to SavingsAccount

```

1. Lines that throw: ... · Balance at the end: ... · `a.describe()` returns: ...
2. If you count the withdrawal before the call: ...

### Question 9 — The manager's bonus

**It prints:** `...`

**The word to add, and where:** ...

1. Why the error from `override` helps: ...

### Find the Error

| Case | Answer |
| :-- | :-- |
| D | What's different about this `describe`: ... The word that would catch it: ... |
| E | Why the compiler can't find `print()`: ... One fix: ... |
| F | What happened to the photo part and `pixels_`: ... The word to add, and where: ... It then prints: ... The rule: ... |
| G | Why the first call runs `Widget`'s version: ... |

---

## Part 4 — Designing a Hierarchy

### Question 10 — The rental shop

**Your diagram:** (link your image here)

1. The virtual function: ... · Classes that override it: ...
2. Why the price is in `Item`, and the gears aren't: ...

### Question 11 — Is a square a rectangle?

**It prints:** rectangle ... · square ...

**What `stretch` expected, and a better test for "is a":** ...

---

## Part 5 — Short Answer

1. **Overloading and overriding**, and when each is decided:
   ...

2. **Replacing and extending**, with an example of each, and how to extend:
   ...

3. **Why write `override`:**
   ...
