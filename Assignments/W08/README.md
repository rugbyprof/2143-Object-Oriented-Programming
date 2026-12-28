<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W08
name: W08
title: Inheritance
description: Is-a and has-a, base and derived classes, constructor chaining, overriding,
  virtual functions, and virtual destructors
category: Assignments
date_due:
  month: 4
  day: 6
  year: 2027
  hour: 2359
```

</details>

## Worksheet 08 — Inheritance

Covers week 10 (Tue Mar 30 and Thu Apr 1). Due **Tuesday, April 6, by 11:59 p.m.** in your course repo. Quiz 8 (Thu Apr 8) is drawn from this sheet. It's also good practice for P02.

It builds on lifetimes from W04, and on relationships and UML from W07.

Review worksheet covering:

- Is-a and has-a: choosing between a base class and a member
- What a derived class gets, and what `public`, `protected`, and `private` let it use
- Constructor chaining: tracing the order in which the base and derived parts are built and destroyed
- Writing a derived class, `SavingsAccount`, and then overriding two of its functions
- Overriding and overloading, and which version of a function runs through a base reference or pointer
- Find the error: a missing `public`, protected data, a base that isn't built, a missing `const`, a hidden function, a destructor that isn't virtual, and a virtual call made too early
- Designing a hierarchy: drawing one in UML, and deciding whether a square is a rectangle
- Short answers, plus a cheat sheet on inheritance

Abstract classes, pure virtual functions, and object slicing are in Worksheet 09.

The code was compiled and run (Apple clang 21, `-std=c++20`), except where it's meant not to compile.

| File | What it is |
| :-- | :-- |
| [W08.pdf](./W08.pdf) | Blank worksheet (9 pages), built from [W08.html](./W08.html) |
| [W08-Answers.md](./W08-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W08/W08-Answers.md` |
