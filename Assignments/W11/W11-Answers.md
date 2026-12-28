# W11 — Designing with Objects: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W11/W11-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. For the drawings in Questions 8 and 9, put a photo or an image file in the same folder and link it.
5. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, April 27**. Work that isn't pushed isn't turned in.

---

## Part 1 — Cohesion and Coupling

### Question 1 — Too many jobs

**Reasons to change `GradeBook`:** ...

| Class | Its one job | Functions |
| :-- | :-- | :-- |
| ... | ... | ... |
| ... | ... | ... |
| ... | ... | ... |
| ... | ... | ... |

1. Classes you could test without a file or a mail server: ...
2. Why `GradeManager` or `Utils` is a warning sign: ...

### Question 2 — How tightly are they tied?

| Version | Order (1 = loosest) |
| :-- | :-- |
| Left: sets `volts_` and `on_` | ... |
| Middle: has a `Sound&` | ... |
| Right: has a `Bell`, and calls `play` | ... |

1. The version a test could check, and how: ...
2. What has to be true of `Bell`'s data: ... · The idea it breaks: ...

---

## Part 2 — Three SOLID Principles

### Question 3 — Open or closed?

**What has to be edited, and what happens with an unknown kind:** ...

**The W09 pattern:** ...

```cpp
class Shipping {

};

class Ground : public Shipping {

};

class Drone : public Shipping {

};
```

### Question 4 — Can it take the place of its base class?

1. What goes wrong, and the principle: ...
2. Why checking first is a poor fix: ...
3. A better design: ...

### Question 5 — Which principle?

| Situation | S, O, or L |
| :-- | :-- |
| `Player` moves, draws, and saves the game | ... |
| Every new monster means four more `case`s | ... |
| `Penguin`'s `fly()` throws an exception | ... |
| The invoice color is in the class that computes the tax | ... |
| `FreeAccount`'s `withdraw` does nothing, and doesn't say so | ... |

---

## Part 3 — Adapter

### Question 6 — Write It: SensorAdapter

```cpp
class SensorAdapter : public Thermometer {

};
```

1. For 500: ... · For 320: ...
2. It inherits from: ... · It has: ...
3. Two reasons not to change `OldSensor`: ...

---

## Part 4 — Composite

### Question 7 — Write It: Box

```cpp
double Box::price() const {

}

int Box::count() const {

}
```

### Question 8 — Boxes in boxes

**The tree of objects:** (link your image here)

**It prints:** `...`

1. Does it ask? ... · How it gets the right price: ...
2. Calls to `Box::price`: ... · What makes it stop: ...
3. Why one toy can't be in two boxes: ...

### Question 9 — Draw it

**Your diagram:** (link your image here)

---

## Part 5 — Observer

### Question 10 — Write It: BidCounter

```cpp
class BidCounter : public BidListener {

};
```

### Question 11 — Predict

**It prints:** `...`

**The bids that the counter missed, and why:** ...

**What you'd change in `Auction` to add a text message:** ...

### Case A — It left early

**What the auction still has, and a function that would help:** ...

---

## Part 6 — Unit Testing

### Question 12 — Which tests find it?

**The bug:** ... · **Tests that would find it:** ...

1. Four other scores to test: ...
2. Do passing tests prove it? ... · Why or why not: ...

### Question 13 — Write It: tests for Box

```cpp

```

### Question 14 — Hard to test

**Why you can't write a good test for it:** ...

```cpp
class Clock {

};

class FakeClock : public Clock {

};

std::string greeting(const Clock& clock) {

}
```

---

## Part 7 — Putting It Together

### Question 15 — Which pattern?

| Situation | Pattern |
| :-- | :-- |
| A folder holds files and other folders | ... |
| The score changes, and three things have to know | ... |
| Miles from a library, but you need kilometers | ... |
| The user picks how the computer plays | ... |
| A level file says "goblin" or "dragon" | ... |
| A menu item can be a dish, or another menu | ... |

1. The difference between Adapter and Strategy: ...

---

## Part 8 — Short Answer

1. **High cohesion and low coupling:**
   ...

2. **Abstract classes and the open/closed principle:**
   ...

3. **When you'd leave a pattern out:**
   ...
