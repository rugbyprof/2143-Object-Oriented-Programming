<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: Q01
name: Q01
title: Classes and Access Control
description: First quiz, from Worksheet 01
category: Assignments
date_due:
  month: 1
  day: 28
  year: 2027
  hour: 1350
```

</details>

## Quiz 01 — Classes and Access Control

Given in class on **Thursday, January 28**, in the last 10–15 minutes. It's one page, worth 20 points, and closed book. Every question is a variant of a question from [Worksheet 01](../../Worksheets/W01/), which was due Tuesday, January 26.

| Question | Points | What it asks | From W01 |
| :-- | :-: | :-- | :-- |
| Q1 Fill in the blank | 4 | `struct` vs. `class` defaults, which tool reports an undefined symbol, `#pragma once`, the Git turn-in order | Q1, Q4, Q6, Q8 |
| Q2 Does it compile? | 6 | `private:` inside a `struct`, a definition missing `Queue::`, and access to another object of the same class | Cases A, B, C |
| Q3 Trace the stack | 5 | push/pop/full on W01's `Stack`, with capacity 4 instead of 5 | Q9 |
| Q4 Write it | 5 | a safe `bool Stack::peek(int& value)` | Q12, short answer 3 |

The names and numbers differ from the worksheet (`Counter`, `Queue`, capacity 4), so memorized answers won't work. Every snippet and the model answer were compiled and run (Apple clang 21, `-std=c++20`).

Blank quiz: [Q01.pdf](./Q01.pdf) (from [Q01.html](./Q01.html)) &middot; Key with grading rubric: [Q01-Key.pdf](./Q01-Key.pdf) (from [Q01-Key.html](./Q01-Key.html))
