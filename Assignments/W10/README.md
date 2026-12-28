<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W10
name: W10
title: Templates & the Standard Library
description: Function and class templates, compile time and run time, containers,
  iterators, algorithms, lambdas, and your own types in containers
category: Assignments
date_due:
  month: 4
  day: 20
  year: 2027
  hour: 2359
```

</details>

## Worksheet 10 — Templates & the Standard Library

Covers week 12 (Tue Apr 13 and Thu Apr 15). Due **Tuesday, April 20, by 11:59 p.m.** in your course repo. Quiz 10 (Thu Apr 22) is drawn from this sheet. P03 starts this week, and it uses templates, lambdas, and the standard library, so this is good practice for it.

It builds on polymorphism from W09, on operators from W03, and on the `Stack` class from W01.

Review worksheet covering:

- Function templates: working out `T`, why some calls don't compile, and writing `countMatches`
- Class templates: a `Stack` for any type, and writing `pop` and `top` outside the class
- Templates or virtual functions: what's decided at compile time, and what's decided at run time
- Choosing a `vector`, a `map`, or a `set`, counting words, and following iterators
- Algorithms with lambdas: sorting, counting, finding, and captures
- Sorting and searching a `vector` of your own `Book` type
- Find the error: comparing addresses, a missing operator, code in the wrong file, two bad iterators, a loop that skips, and a `set` that can't sort
- Short answers, plus a cheat sheet

The code was compiled and run (Apple clang 21, `-std=c++20`), except where it's meant not to compile.

| File | What it is |
| :-- | :-- |
| [W10.pdf](./W10.pdf) | Blank worksheet (8 pages), built from [W10.html](./W10.html) |
| [W10-Answers.md](./W10-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W10/W10-Answers.md` |
