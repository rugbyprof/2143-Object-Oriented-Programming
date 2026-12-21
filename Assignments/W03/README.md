<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W03
name: W03
title: Operator Overloading and Streams
description: Natural interfaces for value types
category: Assignments
date_due:
  month: 2
  day: 9
  year: 2027
  hour: 2359
```

</details>

## Worksheet 03 — Operator Overloading and Streams

Covers week 3 (Tue Feb 2 and Thu Feb 4). Due **Tuesday, February 9, by 11:59 p.m.** in your course repo. This is the last new material before **Exam 1 (Thu Feb 11)**.

The running example is W02's `Time` class, upgraded: `addMinutes` becomes `+=`, `toString` becomes `<<`, and a defaulted `<=>` gives all six comparisons. A `Schedule` class adds `operator[]` and file input, and a small `Duration` class covers conversions. The `Fraction` class is left alone for Tuesday's workshop.

Review worksheet covering:

- Function overloading: which overload wins (exact match, promotion, conversion), a `long` argument that's ambiguous, and why functions can't differ only in return type
- Operators: member vs. non-member (`30 + t`, `cout << t`, `[]`), building `+` on `+=`, why `<<` is a `friend` but `-` isn't, and why `Time - Time` returns an `int`
- Find the error: `<<` written as a member (so `t << cout` compiles), a `void` `<<` that can't chain, returning `ostream` by value, and an `operator+(Time&, int)` that changes its left operand
- Stream input: an `operator>>` that sets `failbit`, reading a file with `while (in >> t)`, a typo (`8:3O`) that gets read as `8:03`, and why `>>` rejects 24:00 when the constructor would wrap it
- `operator[]`: returning a copy vs. a reference, and why both a `const` and a non-`const` version are needed
- Conversions: a silent conversion constructor (`setTimer('A')` sets 65 minutes), `explicit`, and an `operator int` that lets `movie * show` compile
- `<=>`: defaulted comparison goes member by member in declaration order, so declaring `minute_` before `hour_` puts 9:05 before 8:30
- Write it: a `Money` class with `+=`, `+`, `-`, unary minus, `int * Money` in both orders, defaulted `<=>`, and `<<`
- Short answers, plus a cheat sheet of operator signatures

Every snippet and model answer was compiled and run (Apple clang 21, `-std=c++20`). The compiler messages quoted in the key are the actual clang output.

| File                               | What it is                                                                                    |
| :--------------------------------- | :-------------------------------------------------------------------------------------------- |
| [W03.pdf](./W03.pdf)               | Blank worksheet (8 pages), built from [W03.html](./W03.html)                                  |
| [W03-Answers.md](./W03-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W03/W03-Answers.md` |