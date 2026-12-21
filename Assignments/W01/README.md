<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W01
name: W01
title: Classes and Access Control
description: From struct to class, tools, and an array-based Stack
category: Assignments
date_due:
  month: 1
  day: 26
  year: 2027
  hour: 2359
```

</details>

## Worksheet 01 — Classes and Access Control

Covers week 1 (Tue Jan 19 and Thu Jan 21). Due **Tuesday, January 26, by 11:59 p.m.** in your course repo.

Review worksheet covering:

- Tools: what the compiler and the linker each do, `clang++` flags, `CMakeLists.txt`, the Git turn-in sequence (`status` → `add` → `commit` → `push`), a tool check that confirms each student's setup works, and sorting error messages into compiler, linker, warning, or run time
- From `struct` to `class`: a C-style stack whose `top` gets corrupted from `main`, then the "change one word" experiment
- Access control: find the error in three cases (`private:` inside a `struct`, a missing `Stack::`, and access across two objects of the same class, which does compile)
- Header and implementation files: which line goes in which file, `::`, why `#pragma once` is needed, and why switching `data_` to a `vector` doesn't touch `main.cpp`
- An array-based `Stack`: a trace table, "the popped value is still in the array", an off-by-one `push`, and writing `pop`, `size`, and `print`
- Short answers: encapsulation vs. abstraction, why private data makes debugging easier, and an unsafe `peek()`

Constructors, `const`, and `static` are left for week 2 (W02). The stack uses a default member initializer (`int top_ = -1;`), so W01 doesn't need a constructor.

Every snippet and model answer was compiled and run (Apple clang 21, `-std=c++20`). The compiler and linker messages quoted on the worksheet are the actual clang output.

| File                               | What it is                                                                                    |
| :--------------------------------- | :-------------------------------------------------------------------------------------------- |
| [W01.pdf](./W01.pdf)               | Blank worksheet (6 pages), built from [W01.html](./W01.html)                                  |
| [W01-Answers.md](./W01-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W01/W01-Answers.md` |

