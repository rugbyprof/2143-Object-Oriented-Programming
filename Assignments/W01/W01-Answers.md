# W01 — Classes & Access Control: Answers

|                 |      |
| :-------------- | :--- |
| **Name**        |      |
| **GitHub user** |      |
| **Date**        |      |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W01/W01-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, January 26**. Work that isn't pushed isn't turned in.

---

## Part 1 — Tools of the Trade

### Question 1 — Fill in the blank

|   #   | Blank(s)                                                      | Answer    |
| :---: | :------------------------------------------------------------ | :-------- |
|   1   | flag that names the output file · flag that turns on warnings | ... · ... |
|   2   | reads one `.cpp` at a time · joins object files               | ... · ... |
|   3   | CMake's input file                                            | ...       |
|   4   | copies a repo to your machine the first time                  | ...       |
|   5   | stages changed files                                          | ...       |
|   6   | saves a snapshot on your machine                              | ...       |
|   7   | uploads snapshots to GitHub                                   | ...       |
|   8   | lists changed / staged / untracked files                      | ...       |

### Question 2 — Put them in order

1. ...
2. ...
3. ...
4. ...

**Command not needed, and why:** ...

### Question 3 — Tool check

Paste the first line of output from **your** machine.

| Command                                | First line of output |
| :------------------------------------- | :------------------- |
| `clang++ --version` or `g++ --version` | ...                  |
| `cmake --version`                      | ...                  |
| `git config user.name`                 | ...                  |

### Question 4 — Who caught it?

Write **compiler**, **linker**, **warning**, or **run time**.

| Message                                                                                | Caught by |
| :------------------------------------------------------------------------------------- | :-------- |
| `error: use of undeclared identifier 'cout'`                                           | ...       |
| `Undefined symbols ... "Stack::push(int)"` / `undefined reference to Stack::push(int)` | ...       |
| `error: expected ';' after class`                                                      | ...       |
| `warning: unused variable 'count'`                                                     | ...       |
| prints `32767` for a variable that was never given a value                             | ...       |

**What's missing from `clang++ -std=c++20 -o stack main.cpp`, and why does it cause that error?**

...

---

## Part 2 — From `struct` to `class`

### Question 5 — What went wrong?

1. The third `push` writes to `s.data[...]`. Why the `if` doesn't stop it: ...
2. Why the compiler allowed `s.top = 7;`: ...

### Question 6 — Change one word

**Lines that now fail to compile:**

```cpp
// copy each failing line here
```

**The one reason they all fail:** ...

**Fill in:** `struct` members are ... by default; `class` members are ... by default.

---

## Part 3 — Find the Error

| Case  | Compiles? (Y / N) | Explanation (and the fix, if it doesn't compile) |
| :---: | :---------------: | :----------------------------------------------- |
|   A   |        ...        | ...                                              |
|   B   |        ...        | ...                                              |
|   C   |        ...        | ...                                              |

**Case C: in `a.push(3)`, whose `top_` is it?** ...

---

## Part 4 — Header and Implementation Files

### Question 7 — Which file?

| Line                                  | File(s) |
| :------------------------------------ | :------ |
| `#pragma once`                        | ...     |
| `bool Stack::push(int value) { ... }` | ...     |
| `#include "Stack.h"`                  | ...     |
| `int top_ = -1;`                      | ...     |
| `#include <iostream>`                 | ...     |

`::` is the ... operator.

### Question 8 — Short answer

1. Why `redefinition of 'Stack'` happens without `#pragma once`: ...
2. Files that change when `data_` becomes a `std::vector<int>`, whether `main.cpp` changes, and what that says about `private`: ...

---

## Part 5 — An Array-Based Stack

### Question 9 — Trace it

|   #   | Call        | Returns       | `top_` | Contents (bottom → top) |
| :---: | :---------- | :------------ | :----: | :---------------------- |
|   1   | `s.push(8)` | true          |   0    | [8]                     |
|   2   | `s.push(3)` | ...           |  ...   | ...                     |
|   3   | `s.push(6)` | ...           |  ...   | ...                     |
|   4   | `s.pop(v)`  | ... , v = ... |  ...   | ...                     |
|   5   | `s.peek()`  | ...           |  ...   | ...                     |
|   6   | `s.push(1)` | ...           |  ...   | ...                     |
|   7   | `s.push(9)` | ...           |  ...   | ...                     |
|   8   | `s.push(4)` | ...           |  ...   | ...                     |
|   9   | `s.push(7)` | ...           |  ...   | ...                     |
|  10   | `s.size()`  | ...           |  ...   | ...                     |

### Question 10 — Is it a bug?

...

### Question 11 — Case D

- Pushes that return `true`: ...
- Index the last successful push writes to, and why that's a problem: ...
- The fix:

```cpp
// corrected line(s)
```

### Question 12 — Write it

```cpp
// Stack.cpp

bool Stack::pop(int& value) {

}

int Stack::size() {

}

void Stack::print() {

}
```

---

## Part 6 — Short Answer

1. **Encapsulation vs. abstraction** (define each, plus a `Stack` example of each):
   ...

2. **Why only `push` and `pop` changing `top_` makes debugging easier:**
   ...

3. **`peek()` on an empty stack** (what happens, and one way to make it safer):
   ...
