<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W04
name: W04
title: Lifetime and Copy Semantics
description: Who owns the memory? Destructors, deep copies, and the Rule of Three
category: Assignments
date_due:
  month: 2
  day: 23
  year: 2027
  hour: 2359
```

</details>

## Worksheet 04 — Lifetime and Copy Semantics

Covers week 5 (Tue Feb 16 and Thu Feb 18). Due **Tuesday, February 23, by 11:59 p.m.** in your course repo. Quiz 4 (Thu Feb 25) is drawn from this sheet.

The running example is W01's `Stack`, moved to the heap: `int data_[5]` becomes `int* data_` from `new[]`, with a destructor and a `grow()` that doubles the capacity. A `Tracer` class that prints when it's born and when it dies makes lifetimes visible. Move semantics, the Rule of Five, and the Rule of Zero are left for week 6.

Review worksheet covering:

- Object lifetime: tracing constructor and destructor output through nested scopes, a global, a function call, and `new`/`delete`, including a heap object that's never deleted
- Where objects live: stack, heap, or static, and the difference between a pointer and the object it points to
- Find the error with `new` and `delete`: an early return that leaks, `delete` on an array from `new[]`, a dangling alias after `delete` (and why `delete nullptr` is safe), and returning the address of a local that "works" anyway
- Destructors: why W01's `Stack` didn't need one, the initializer-order trap from W02 with `new int[capacity_]`, and writing `grow()` in the right order
- Shallow vs. deep copy: the compiler's copy shares the array, `b.pop` returns a value `a` pushed, and the program crashes with a double delete at the closing brace; a memory diagram of each version
- The copy constructor vs. copy assignment: which one runs on each of ten lines (`Stack b = a;` is not assignment), pass by value, and why only assignment calls `delete[]`
- Find the error with copy functions: a copy constructor taking its parameter by value, an assignment that returns `void` and leaks, and an assignment that deletes first and breaks on self-assignment
- The Rule of Three: which of five classes need it, including a pointer the class doesn't own and a resource that isn't memory
- Write it: the Big Three for a `Playlist` that owns a `std::string` array
- Short answers, plus a cheat sheet on ownership

Every snippet and model answer was compiled and run (Apple clang 21, `-std=c++20`). The memory bugs were confirmed with AddressSanitizer or by counting allocations, and the compiler messages quoted in the key are the actual clang output.

| File                               | What it is                                                                                    |
| :--------------------------------- | :-------------------------------------------------------------------------------------------- |
| [W04.pdf](./W04.pdf)               | Blank worksheet (9 pages), built from [W04.html](./W04.html)                                  |
| [W04-Answers.md](./W04-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W04/W04-Answers.md` |
