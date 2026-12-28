<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W09
name: W09
title: Polymorphism
description: Abstract classes, pure virtual functions, object slicing, containers
  of base pointers, and the Strategy and Factory patterns
category: Assignments
date_due:
  month: 4
  day: 13
  year: 2027
  hour: 2359
```

</details>

## Worksheet 09 — Polymorphism

Covers week 11 (Tue Apr 6 and Thu Apr 8). Due **Tuesday, April 13, by 11:59 p.m.** in your course repo. Quiz 9 (Thu Apr 15) is drawn from this sheet. P02 is due that Thursday too, and it uses many of the same ideas, so don't leave both for the last week.

It builds on `virtual` and `override` from W08, on UML from W07, and on `unique_ptr` from W06.

Review worksheet covering:

- Abstract classes and pure virtual functions: what you can and can't create, and writing a new `Shape`
- Object slicing: when a copy loses the derived part, and how to prevent it
- Containers of `unique_ptr` to a base class: tracing one, and writing `totalArea` and `largest`
- Strategy: price rules that a shopping cart can swap while the program runs, and when to use inheritance instead
- Factory: writing `makeShape`, and why it's the only place that names every class
- Find the error: a missing `const`, a loop that copies, asking an object for its type, a missing rule, and a reference to a local
- Short answers, plus a cheat sheet on polymorphism

The code was compiled and run (Apple clang 21, `-std=c++20`), except where it's meant not to compile.

| File | What it is |
| :-- | :-- |
| [W09.pdf](./W09.pdf) | Blank worksheet (8 pages), built from [W09.html](./W09.html) |
| [W09-Answers.md](./W09-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W09/W09-Answers.md` |
