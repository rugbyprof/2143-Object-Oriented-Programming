<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: Q03
name: Q03
title: Operator Overloading
description: Third quiz, from Worksheet 03
category: Assignments
date_due:
  month: 2
  day: 18
  year: 2027
  hour: 1350
```

</details>

## Quiz 03 — Operator Overloading

Given in class on **Thursday, February 18**, in the last 10–15 minutes. It's one page, worth 20 points, and closed book. Every question is a variant of a question from [Worksheet 03](../../Worksheets/W03/), which was due Tuesday, February 9. Thursday, February 11 is Exam 1, so this is the first quiz after the exam.

The quiz uses a new class, `Vec2` (a 2-D integer vector), in place of W03's `Time`. It has `+=` and `*=` as members, non-member `+` and both orders of `*`, a non-member `<<` that uses the public getters, and a defaulted `==` with no `<=>`.

| Question | Points | What it asks | From W03 |
| :-- | :-: | :-- | :-- |
| Q1 Member or non-member? | 5 | `+=`, `int * Vec2`, `cout <<`, `[]`, `==`: must be member, must be non-member, or either | Q3 |
| Q2 What's wrong? | 6 | `<<` written as a member, `operator[]` returning `int` by value, and a defaulted `<=>` with the members in the wrong order | Cases A and D (Q7), Q8 |
| Q3 Predict and explain | 4 | output of `+`, `+=`, `2 * b`, `==`; why `Vec2` has no `<`; which keyword stops `a == 5` | Q4, Q5, Part 5 (Case E) |
| Q4 Write it | 5 | `operator+` built on `+=` with the left side by value, and a chainable `operator<<` that uses `out` | Q5, Cases B and C, Q9 |

Every snippet and the model answer were compiled and run (Apple clang 21, `-std=c++20`). The compiler messages quoted in the key are the actual clang output.

Blank quiz: [Q03.pdf](./Q03.pdf) (from [Q03.html](./Q03.html)) &middot; Key with grading rubric: [Q03-Key.pdf](./Q03-Key.pdf) (from [Q03-Key.html](./Q03-Key.html))
