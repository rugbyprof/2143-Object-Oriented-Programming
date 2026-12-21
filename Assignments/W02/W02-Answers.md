# W02 — Constructors, `const` & `static`: Answers

| | |
| :-- | :-- |
| **Name** | |
| **GitHub user** | |
| **Date** | |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W02/W02-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, February 2**. Work that isn't pushed isn't turned in.

---

## Part 1 — Which Constructor Runs?

### Question 1 — Which one, and what time?

Constructor: **()**, **(h, m)**, **(h, m, p)**, or **error / not an object**.

| Line | Constructor | `toString()` |
| :-- | :-- | :-- |
| `Time a;` | ... | ... |
| `Time b(9, 5);` | ... | ... |
| `Time c{21, 30};` | ... | ... |
| `Time d(9, 30, Period::PM);` | ... | ... |
| `Time e(25, 70);` | ... | ... |
| `Time f();` | ... | ... |
| `Time g(9);` | ... | ... |

### Question 2 — Short answer

1. What `Time f();` actually declares, and two ways to make a default `Time`: ...
2. Why it's good that `Time g(9);` is an error: ...
3. Why it matters that no `Time` can hold garbage: ...

---

## Part 2 — Member Initializer Lists and `this`

### Case A

- What it prints, and why: ...
- Fix 1, using `this`:

```cpp

```

- Fix 2, using an initializer list:

```cpp

```

### Case B

- Compiles? (Y / N) ... What's wrong: ...

```cpp
// working constructor

```

### Case C

- Where the second `Time` came from: ...

```cpp
// constructor that prints 1

```

- Which version still compiles if `Time` has no default constructor: ...

### Case D

- Why `high()` is garbage: ...
- Two fixes:
  1. ...
  2. ...

---

## Part 3 — Delegating Constructors and `*this`

### Question 3

1. Times `++count_` runs for `Time d(9, 30, Period::PM);`: ... Two reasons delegating beats copying: ...
2. What `Time(12, 15, Period::AM)` passes to `Time(int, int)`: ...

### Question 4 — Chaining with `*this`

1. `t.toString()` is ... It works because: ...
2. If `addMinutes` returned `Time` instead of `Time&`, `t` would be ... because: ...

### Case E

- Compiles? (Y / N) ... Which line fails, and why: ...
- Smallest fix: ...

---

## Part 4 — `const` Correctness

### Case F

1. ...
2. ...
3. ...

**Why `const Point&` instead of `Point`:** ...

**Why `const Point&` instead of `Point&`:** ...

### Question 5 — Should it be `const`?

Answer **const**, **not const**, or **can't be const**, with a reason.

| Member | Answer and reason |
| :-- | :-- |
| `int hour()` | ... |
| `std::string toString()` | ... |
| `Time& addMinutes(int minutes)` | ... |
| `Time(int hour, int minute)` | ... |
| `static int count()` | ... |

---

## Part 5 — `static` Members

### Question 6

1. The program prints: `...`
2. Is `a.count()` a different count from `Time::count()`? ...
3. Why Case G can't use `minutes_`: ...
4. Where `count_` and `kMinutesPerDay` are stored, and why it matters: ...

---

## Part 6 — Class Invariants

### Question 7 — Trace `wrap`

| `minutes` | `minutes % 1440` | `wrap(minutes)` | As a time |
| :-: | :-: | :-: | :-- |
| 1570 | ... | ... | ... |
| -60 | ... | ... | ... |
| 2880 | ... | ... | ... |
| -1500 | ... | ... | ... |

1. Why `minutes % 1440` isn't enough on its own: ...
2. Members you must check, and why you can skip the `const` ones: ...
3. A class where wrapping is right: ... A class where clamping is right: ...

---

## Part 7 — `enum class`

### Question 8

1. Lines that don't compile, with a reason for each: ... Value of `m`: ...
2. Why the two plain `enum`s clash, and how `enum class` fixes it: ...
3. `Time(9, 30, true)` or `Time(9, 30, Period::PM)`? Why: ...

---

## Question 9 — Write It: `Thermostat`

```cpp
enum class Mode { Off, Heat, Cool };

class Thermostat {
public:

private:

};
```

**What your class prints** for `a.target()`, `b.target()`, `c.target()`, `Thermostat::count()`: `...`

---

## Part 8 — Short Answer

1. **Three situations where a member must be set in the initializer list:**
   ...

2. **W01's `Stack` invariant** (which members establish, preserve, or can't affect it):
   ...
