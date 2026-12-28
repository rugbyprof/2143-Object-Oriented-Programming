# W09 — Polymorphism: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W09/W09-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. For the diagram in Question 11, put a photo or an image file in the same folder and link it.
5. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, April 13**. Work that isn't pushed isn't turned in.

---

## Part 1 — Abstract Classes

### Question 1 — Does it compile?

| Line | Compiles? (y / n) |
| :-- | :-- |
| `Shape s;` | ... |
| `Square q(3);` | ... |
| `Blob b;` | ... |
| `Shape& r = q;` | ... |
| `Shape copy = q;` | ... |
| `std::unique_ptr<Shape> p = std::make_unique<Square>(3);` | ... |

1. What a `Shape&` or a `Shape*` really refers to: ...
2. `q.print();` prints: ... · How it gets the right name and area: ...
3. The mistake the compiler no longer catches: ...

### Question 2 — Write It: a new shape

```cpp
class Rectangle : public Shape {

};
```

1. Why deriving both from `Shape` is better: ...

### Case A — Which function is missing?

**What's wrong with `area`, and the word that would help:** ...

### Question 3 — Why bother?

1. Does `Shape::print` have to change? ... · Be compiled again? ... · Why: ...

---

## Part 2 — Slicing and Containers

### Question 4 — Whole or sliced?

| Row | Code | Prints |
| :-- | :-- | :-- |
| 1 | `Pet a = rex;` | ... |
| 2 | `Pet& b = rex;` | ... |
| 3 | `byValue(rex);` | ... |
| 4 | `byRef(rex);` | ... |
| 5 | `std::vector<Pet>` | ... |
| 6 | `std::vector<std::unique_ptr<Pet>>` | ... |

1. The part of `rex` that was lost in the first row: ...
2. Rows that wouldn't compile: ... · Why that's a good thing: ...

### Question 5 — A container of shapes

**It prints:** `...`

**Who deletes the shapes, and when:** ...

### Question 6 — Write It: two functions for any shapes

```cpp
double totalArea(const std::vector<std::unique_ptr<Shape>>& shapes) {

}

const Shape* largest(const std::vector<std::unique_ptr<Shape>>& shapes) {

}
```

1. `totalArea` returns: ... · `largest` returns a pointer to the: ...
2. Why `largest` returns a plain pointer: ...
3. Two reasons why the vector holds pointers: ...

### Find the Error

| Case | Answer |
| :-- | :-- |
| B | What the loop tries to copy, and why it can't: ... The fix: ... |
| C | What has to change for a `Triangle`, and what happens if they forget: ... What the code should say: ... |

---

## Part 3 — Strategy

### Question 7 — Write It: two price rules

```cpp
class PercentOff : public PriceRule {

};

class TenOffFifty : public PriceRule {

};
```

### Question 8 — Swap the rule

**It prints:** `...`

**What happens to the old rule, and who does it:** ...

### Question 9 — Count the classes

1. With inheritance alone: ... · With strategies, others needed: ... · New classes for a fifth discount: ... and ...
2. `Cart` and `PriceRule`: ... · `PercentOff` and `PriceRule`: ...

### Case D — No rule at all

**What `rule_` is, and a better default constructor:** ...

### Question 10 — Inherit, or use a strategy?

| Situation | inherit or strategy |
| :-- | :-- |
| A contact list that can be sorted in different ways | ... |
| Savings accounts and checking accounts | ... |
| A map app that finds different kinds of routes | ... |
| Hourly and salaried employees | ... |

1. What you looked for: ...
2. One thing composition lets you do that inheritance doesn't: ...

### Question 11 — Draw it

**Your diagram:** (link your image here)

---

## Part 4 — Factory

### Question 12 — Write It: `makeShape`

```cpp
std::unique_ptr<Shape> makeShape(const std::string& kind, double a, double b) {

}
```

1. Why it returns a `unique_ptr<Shape>`: types ... · ownership ...
2. Has to change for a `Triangle`? `makeShape` ... · `totalArea` ... · `largest` ... · `Square` ...

### Case E — It worked once

**What the reference refers to, and how Question 12 avoids this:** ...

### Question 13 — One chain of ifs

1. Why one chain in the factory is all right: ...

---

## Part 5 — Short Answer

1. **Polymorphism**, using `shape->area()`:
   ...

2. **Slicing**, and two ways to prevent it:
   ...

3. **What Strategy solves, and what a factory solves:**
   ...
