<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: Q02
name: Q02
title: Constructors, const, and static
description: Second quiz, from Worksheet 02
category: Assignments
date_due:
  month: 2
  day: 4
  year: 2027
  hour: 1350
```

</details>

## Quiz 02 — Constructors, `const`, and `static`

Given in class on **Thursday, February 4**, in the last 10–15 minutes. It's one page, worth 20 points, and closed book. Every question is a variant of a question from [Worksheet 02](../../Worksheets/W02/), which was due Tuesday, February 2.

The quiz uses a new class, `Battery`, in place of W02's `Time`. The charge is clamped to 0–100, the default constructor delegates, `drain` returns `*this`, and there's a static count.

| Question | Points | What it asks | From W02 |
| :-- | :-: | :-- | :-- |
| Q1 Which constructor? | 5 | overload choice, clamping, the `Battery d();` function declaration, an array of defaults, and the static count with delegation | Q1, Q2, Q3, Q6 |
| Q2 What's wrong? | 6 | a parameter hiding a member (`name = name`), a `const` member set in the body, and a non-`const` getter called through `const&` | Cases A, B, F |
| Q3 Short answer | 4 | chaining through `Battery&` with a clamp, why a static function can't use `percent_`, `enum class` to `int` | Q4, Q6, Q8 |
| Q4 Write it | 5 | delegating constructor, initializer list with `clamp`, count once, and `drain` that keeps the invariant and returns `*this` | Q3, Q7, Q9 |

Every snippet and the model answer were compiled and run (Apple clang 21, `-std=c++20`). The compiler messages quoted in the key are the actual clang output.

Blank quiz: [Q02.pdf](./Q02.pdf) (from [Q02.html](./Q02.html)) &middot; Key with grading rubric: [Q02-Key.pdf](./Q02-Key.pdf) (from [Q02-Key.html](./Q02-Key.html))
