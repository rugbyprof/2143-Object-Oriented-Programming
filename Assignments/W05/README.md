<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W05
name: W05
title: Move Semantics
description: Stealing instead of copying with rvalues, move functions, and the Rules
  of Five and Zero
category: Assignments
date_due:
  month: 3
  day: 2
  year: 2027
  hour: 2359
```

</details>

## Worksheet 05 — Move Semantics

Covers week 6 (Tue Feb 23 and Thu Feb 25). Due **Tuesday, March 2, by 11:59 p.m.** in your course repo. Quiz 5 (Thu Mar 4) is drawn from this sheet.

The running example is still W04's `Stack`, now with move functions next to its Big Three. `Playlist` from W04 comes back twice: once with the Rule of Five, and once with the Rule of Zero. Smart pointers and exceptions are left for week 7.

Review worksheet covering:

- Lvalues and rvalues: sorting ten expressions, which overload runs for `const Stack&` and `Stack&&`, and which reference declarations compile
- `std::move` as a cast that moves nothing by itself, and why a named rvalue reference is an lvalue
- The move constructor: drawing memory after a copy and after a move, and what a moved-from object can still be used for
- What a new "empty shell" state does to code written before moves existed: W04's `grow()` with a capacity of 0
- Move assignment: writing it for `Stack`, and which of the five functions (or none) runs on each of twelve lines, including copy elision
- Find the error: a source that isn't emptied, a `const Stack&&` parameter, a leaked array, and `return std::move(s);`
- The Rule of Five: what the compiler stops writing when you declare one of them, why `vector` cares about `noexcept`, and a class that can be moved but not copied
- `= default` and `= delete`
- The Rule of Zero: rewriting `Playlist` with a `std::vector`, and an empty destructor that quietly turns moves into copies
- Short answers, plus a cheat sheet on moving

Every snippet was compiled and run (Apple clang 21, `-std=c++20`).

| File | What it is |
| :-- | :-- |
| [W05.pdf](./W05.pdf) | Blank worksheet (9 pages), built from [W05.html](./W05.html) |
| [W05-Answers.md](./W05-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W05/W05-Answers.md` |
