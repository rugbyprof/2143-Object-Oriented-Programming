# W06 — RAII, Smart Pointers & Exceptions: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W06/W06-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, March 9**. Work that isn't pushed isn't turned in.

---

## Part 1 — RAII

### Question 1 — Three ways out

|  n  | `raw(n)` prints | `smart(n)` prints |
| :-: | :-------------- | :---------------- |
|  5  | ...             | ...               |
|  0  | ...             | ...               |
| -1  | ...             | ...               |

1. Calls to `raw` that leak: ...
2. Why `smart` is still the better design: ...
3. W05's name for this rule: ...

### Question 2 — Write It: an RAII class

```cpp
class Connection {

};
```

1. Which connections get closed, in what order, and what the `catch` prints: ...
2. Does `c`'s destructor run? Why is that what we want? ...
3. Why this destructor doesn't need the `if`: ...

---

## Part 2 — One Owner: `std::unique_ptr`

### Question 3 — Which lines compile?

| Line                                         | Y / N |
| :------------------------------------------- | :---: |
| `std::unique_ptr<Tracer> b = a;`             |  ...  |
| `std::unique_ptr<Tracer> b = std::move(a);`  |  ...  |
| `std::unique_ptr<Tracer> b = new Tracer("b");` |  ...  |
| `Tracer* p = a.get();`                       |  ...  |
| `take(a);`                                   |  ...  |
| `take(std::move(a));`                        |  ...  |
| `look(*a);`                                  |  ...  |
| `v.push_back(std::move(a));`                 |  ...  |

1. The W04 bug that copies would cause: ...
2. What the signatures of `take` and `look` tell the caller: ...

### Question 4 — Trace the owners

**It prints:** `...`

**Why `-b` isn't printed at the closing brace:** ...

### Find the Error

| Case | Answer                                                                     |
| :--: | :------------------------------------------------------------------------- |
|  A   | What goes wrong: ... How `make_unique` prevents it: ...                    |
|  B   | The bug: ... The function they meant: ...                                  |
|  C   | Who owns the object: ... What happens when `a` goes out of scope: ...      |
|  D   | The W04 rule it breaks: ... Fix with a `unique_ptr`: ... Fix without a pointer: ... |

### Question 5 — A different way to clean up

| The file…            | What happens | Is `fclose` called? |
| :------------------- | :----------- | :------------------ |
| has a line in it     | ...          | ...                 |
| exists, but is empty | ...          | ...                 |
| doesn't exist        | ...          | ...                 |

1. Why `fclose` must not be called when `file` holds `nullptr`: ...

---

## Part 3 — Shared Owners: `std::shared_ptr`

### Question 6 — Count the owners

**It prints:** `...`

**The line that deleted the `Tracer`, and why that one:** ...

### Question 7 — A circle of owners

Text boxes and arrows are fine, or put a photo of your drawing in the folder and link it here.

```text

```

1. Counts just before the closing brace: ... and ... Just after it: ... and ...
2. Why a `weak_ptr` fixes it: ...

### Question 8 — Which one?

Write **object**, **unique_ptr**, **shared_ptr**, or **reference**.

| Situation                                                                           | Which? |
| :---------------------------------------------------------------------------------- | :----- |
| A function reads a `Playlist` and prints it.                                        | ...    |
| A `Car` has exactly one `Engine`, built with the car.                               | ...    |
| A factory function makes a new `Tracer` and hands it to the caller.                 | ...    |
| Three windows show the same document, and it should close when the last window does. | ...    |

---

## Part 4 — Exceptions

### Question 9 — Trace the unwinding

- `run(1)` prints: `...`
- `run(5)` prints: `...`

1. What this tells you about when the locals are destroyed: ...

### Question 10 — Which catch?

| `load` throws…                     | Block |
| :--------------------------------- | :---: |
| `FileError("scores.txt", 7)`       |  ...  |
| `std::out_of_range("index 9")`     |  ...  |
| `std::runtime_error("disk full")`  |  ...  |
| `42`                               |  ...  |

### Find the Error

| Case | Answer                                                        |
| :--: | :------------------------------------------------------------ |
|  E   | It prints: ... The rule for ordering `catch` blocks: ...      |
|  F   | What happens to the `FileError` without the `&`: ...          |

### Question 11 — Write It: throw it

```cpp
class InsufficientFunds

void Account::withdraw(int amount) {

}
```

---

## Part 5 — Staying Correct When Something Throws

### Question 12 — Two versions of `resize`

1. What `g.data_` points at with version 1, and what happens in `g`'s destructor: ...
2. What `g` holds with version 2, and which guarantee that is: ...
3. What else W04's order buys you: ...

### Question 13 — Promises

1. What `noexcept` does when an exception tries to get out: ...
2. The guarantee W05's move functions give: ...
3. The guarantee your `withdraw` gives: ...

### Case G — The constructor that throws

**Which destructor doesn't run, which one does, and your fix:** ...

### Question 14 — Throw, or something else?

1. `Image::load` can't open the file: ...
2. The item isn't in the list: ...
3. Why `Image` shouldn't print a message and call `exit(1)`: ...

---

## Part 6 — Short Answer

1. **What RAII means**, and why it matters more with exceptions:
   ...

2. **What a classmate loses** by changing every `unique_ptr` to a `shared_ptr`:
   ...

3. **Why catch by `const` reference**, and not by value:
   ...
