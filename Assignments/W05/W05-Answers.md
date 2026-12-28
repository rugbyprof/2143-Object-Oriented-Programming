# W05 — Move Semantics: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W05/W05-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, March 2**. Work that isn't pushed isn't turned in.

---

## Part 1 — Lvalues and Rvalues

### Question 1 — Lvalue or rvalue?

| Expression | Which? | Expression     | Which? |
| :--------- | :----- | :------------- | :----- |
| `n`        | ...    | `a`            | ...    |
| `42`       | ...    | `Stack(8)`     | ...    |
| `n + 1`    | ...    | `makeStack(3)` | ...    |
| `*p`       | ...    | `std::move(a)` | ...    |
| `++n`      | ...    | `n++`          | ...    |

### Question 2 — Which overload runs?

| Call                | 1 or 2? | Call               | 1 or 2? |
| :------------------ | :-----: | :----------------- | :-----: |
| `f(a);`             |   ...   | `f(c);`            |   ...   |
| `f(makeStack(3));`  |   ...   | `f(std::move(c));` |   ...   |
| `f(std::move(a));`  |   ...   | `f(r);`            |   ...   |

1. Why `f(std::move(c))` doesn't run version 2: ...
2. Why the expression `r` is an lvalue: ...

### Case A — Which lines compile?

- The two lines that don't compile, and what each one tries to do: ...
- The kind of reference that accepts both lvalues and rvalues: ...

---

## Part 2 — The Move Constructor

### Question 3 — Draw the memory

Text boxes and arrows are fine, or put a photo of your drawing in the folder and link it here.

**After `Stack b = a;`:**

```text

```

**After `Stack b = std::move(a);`:**

```text

```

1. Values copied out of 1,000,000: Copy ... Move ...
2. The lines that need `other` to be non-`const`: ...
3. Why it needs neither `new` nor `delete[]`: ...

### Question 4 — Predict the output

**It prints:** `...`

**What happened to the array that held the 9:** ...

### Case B — `grow()` after a move

1. `newCapacity` is ...
2. Where `push` writes the 9, and why that's a bug: ...
3. The fixed line:

```cpp

```

### Question 5 — A shell with nothing in it

1. What `delete[] data_;` does when `data_` is `nullptr`: ...
2. The safe ones, and why the other isn't a good idea: ...

---

## Part 3 — Move Assignment

### Question 6 — Write It: move assignment

```cpp
Stack& Stack::operator=(Stack&& other) noexcept {

}
```

**What happens to `a` in `a = std::move(a)` without the self-check:** ...

### Question 7 — Which one runs?

Write **constructor**, **copy constructor**, **move constructor**, **copy assignment**, **move assignment**, or **none**.

| Line                        | Runs |
| :-------------------------- | :--- |
| `Stack a(4);`               | ...  |
| `Stack b = a;`              | ...  |
| `Stack c = std::move(a);`   | ...  |
| `b = c;`                    | ...  |
| `b = std::move(c);`         | ...  |
| `b = Stack(8);`             | ...  |
| `Stack d = Stack(8);`       | ...  |
| `byValue(b);`               | ...  |
| `byValue(std::move(b));`    | ...  |
| `std::move(d);`             | ...  |
| `Stack&& r = std::move(d);` | ...  |
| `Stack e = r;`              | ...  |

1. `Stack` objects created by `Stack d = Stack(8);`: ...
2. What `std::move(d);` does to `d` by itself, and why: ...
3. Why `Stack e = r;` doesn't move: ...

### Find the Error

| Case | Answer                                                                          |
| :--: | :------------------------------------------------------------------------------ |
|  C   | Compiles? ... What goes wrong, and when: ... The W04 bug it matches: ...        |
|  D   | Compiles? ... What's wrong with the `const`: ...                                |
|  E   | Compiles? ... What happens to the old array: ...                                |
|  F   | The last line should be: ... Why the "optimized" one is slower: ...             |

---

## Part 4 — The Rule of Five

### Question 8 — W04's `Stack`, with only the Big Three

- Compiles? ... The function that runs on line 3: ... It prints: `...`
- Why nobody notices this bug: ...

### Question 9 — Why `noexcept`?

1. The old array if the second move throws, and why copying is safer: ...
2. Why the promise is easy to keep: ...

### Case G — Which lines compile?

| Line                        | Y / N |
| :-------------------------- | :---: |
| `Connection b = a;`         |  ...  |
| `Connection c = connect();` |  ...  |
| `use(a);`                   |  ...  |
| `use(std::move(a));`        |  ...  |
| `look(a);`                  |  ...  |
| `e = a;`                    |  ...  |

**Why copying is forbidden, and what the destructor's `if` has to do with moving:** ...

### Question 10 — Write It: `Playlist`, Rule of Five

```cpp
// move constructor

// move assignment

```

**What it prints:** `...`

1. Why it's fine to use `road` again: ...
2. What `cout << home[0];` would do: ...

---

## Part 5 — The Rule of Zero

### Question 11 — Write It: `Playlist`, Rule of Zero

```cpp
class Playlist {

};
```

1. How many of the five you wrote: ...
2. Same line printed? What moves the songs now: ...

### Case H — The empty destructor

**What it changed, and the best fix:** ...

### Question 12 — Zero, five, or no copies?

| Class        | Zero / five / move only | Reason |
| :----------- | :---------------------: | :----- |
| `Time`       |           ...           | ...    |
| `Stack`      |           ...           | ...    |
| `Schedule`   |           ...           | ...    |
| `Student`    |           ...           | ...    |
| `Connection` |           ...           | ...    |
| `Cursor`     |           ...           | ...    |

---

## Part 6 — Short Answer

1. **Copying vs. moving a `Stack`**, and what each does to the original:
   ...

2. **What `std::move(a)` really does**, and what does the emptying:
   ...

3. **Why not write `std::move` on every line that copies:**
   ...

4. **The rule P01's `Image` follows**, and what you get for free:
   ...
