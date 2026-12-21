<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W02
name: W02
title: Constructors, const, and static
description: Building valid objects
category: Assignments
date_due:
  month: 2
  day: 2
  year: 2027
  hour: 2359
```

</details>

## Worksheet 02 — Constructors, `const`, and `static`

Covers week 2 (Tue Jan 26 and Thu Jan 28). Due **Tuesday, February 2, by 11:59 p.m.** in your course repo.

Most of the worksheet uses one running example, a `Time` class that stores minutes after midnight. It has three overloaded constructors (one delegates to another), `const` getters, `addMinutes` returning `*this`, a static object count, and an `enum class Period`.

Review worksheet covering:

- Which constructor runs: overload resolution, brace initialization, wrapping past midnight, the most vexing parse (`Time f();`), and a missing `Time(int)`
- Member initializer lists and `this`: a parameter hiding a member (`x = x`), a `const` member assigned in the body, a member object that gets built twice (`Time::count()` prints 2), and initialization order following declaration order
- Delegating constructors: why the counting and the invariant belong in one constructor, the 12 AM edge case, chaining through `Time&` vs. a returned copy, and default arguments that make `Point()` ambiguous
- `const` correctness: three errors in a `Point`/`distance` example, why parameters are `const T&`, and deciding which members can be `const`
- `static` members: predicting a count (including `Time trip[2]`), why a static function can't use `minutes_`, and why `sizeof(Time)` is 4
- Class invariants: tracing `wrap` with negative input (C++ `%` can be negative), and wrapping vs. clamping
- `enum class` vs. plain `enum`: scoped names, no implicit `int` conversion, and enumerator clashes
- Write it: a `Thermostat` class combining a clamped invariant, an initializer list, delegation, `const` getters, a static count, and `enum class Mode`
- Short answers that tie back to W01's `Stack` invariant

Operator overloading, streams, and `explicit` are left for week 3 (W03), and copying for week 5. `toString()` is used instead of `operator<<`.

Every snippet and model answer was compiled and run (Apple clang 21, `-std=c++20`). The compiler messages quoted in the key are the actual clang output.

| File                               | What it is                                                                                    |
| :--------------------------------- | :-------------------------------------------------------------------------------------------- |
| [W02.pdf](./W02.pdf)               | Blank worksheet (7 pages), built from [W02.html](./W02.html)                                  |
| [W02-Answers.md](./W02-Answers.md) | Markdown answer template. Students copy it into their repo as `Worksheets/W02/W02-Answers.md` |
