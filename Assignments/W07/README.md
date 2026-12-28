<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W07
name: W07
title: Object Relationships & UML
description: Association, aggregation, and composition, delegation, and reading and
  drawing class diagrams
category: Assignments
date_due:
  month: 3
  day: 23
  year: 2027
  hour: 2359
```

</details>

## Worksheet 07 — Object Relationships & UML

Covers week 8 (Tue Mar 9 and Thu Mar 11). Due **Tuesday, March 23, by 11:59 p.m.** in your course repo, the first class day after Spring Break. It's the last worksheet before Exam 2 (Thu Mar 25). Quiz 7 (Thu Apr 1) is drawn from this sheet.

It uses `Card`, `Deck`, and `Hand` from class, and builds on lifetimes and ownership from W04 to W06.

Review worksheet covering:

- Association, aggregation, and composition: naming them from a description and from a class's data members
- Lifetimes: which objects are built and destroyed along with the whole, and what copying the whole does to its parts
- Find the error: a pointer to a local, a pointer into a vector that grows, and a hand that points at the deck's cards
- Delegation: writing `Hand` and `Player`, and choosing which class should have each function
- Find the error: a function that gives away a private vector, a class that contains itself, and two classes that need each other
- Planning a small system from a description, before writing any code
- UML class diagrams: reading one, turning one into code, and drawing one from code
- Short answers, plus a cheat sheet on relationships and UML

The code was compiled and run (Apple clang 21, `-std=c++20`), except where it's meant not to compile.

| File | What it is |
| :-- | :-- |
| [W07.pdf](./W07.pdf) | Blank worksheet (9 pages), built from [W07.html](./W07.html) |
| [W07-Answers.md](./W07-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W07/W07-Answers.md` |
