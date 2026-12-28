<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W06
name: W06
title: RAII, Smart Pointers & Exceptions
description: Tying resources to objects, smart pointers and who owns what, and code
  that stays correct when something throws
category: Assignments
date_due:
  month: 3
  day: 9
  year: 2027
  hour: 2359
```

</details>

## Worksheet 06 — RAII, Smart Pointers & Exceptions

Covers week 7 (Tue Mar 2 and Thu Mar 4). Due **Tuesday, March 9, by 11:59 p.m.** in your course repo. Quiz 6 (Thu Mar 11) is drawn from this sheet.

It builds on W04 and W05: destructors, ownership, and moving. `Tracer` from W04 is back to show when each object is destroyed. P01's `Image` class uses RAII, a `unique_ptr`, and exceptions.

Review worksheet covering:

- RAII: cleanup that happens on every way out of a function, and writing a class that owns a connection
- `std::unique_ptr`: which lines compile, tracing who owns what, and what a function's parameter type says about ownership
- Find the error: two owners of one object, `release()` when `reset()` was meant, deleting the result of `get()`, and an array in the wrong kind of `unique_ptr`
- A `unique_ptr` with its own cleanup function (`fopen` and `fclose`), the way P01 uses `stbi_load`
- `std::shared_ptr`: counting owners, two objects that keep each other alive, and fixing that with `std::weak_ptr`
- Choosing between a plain object, a `unique_ptr`, a `shared_ptr`, and a reference
- Exceptions: tracing stack unwinding, which `catch` block runs, `catch` blocks in the wrong order, and catching by value
- Writing your own exception class and a function that throws it
- The basic, strong, and `noexcept` guarantees, a constructor that throws, and when not to throw
- Short answers, plus a cheat sheet on owners and exceptions

Every snippet was compiled and run (Apple clang 21, `-std=c++20`), except the ones that are meant not to compile.

| File | What it is |
| :-- | :-- |
| [W06.pdf](./W06.pdf) | Blank worksheet (9 pages), built from [W06.html](./W06.html) |
| [W06-Answers.md](./W06-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W06/W06-Answers.md` |
