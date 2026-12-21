# W03 — Operator Overloading & Streams: Answers

|                 |      |
| :-------------- | :--- |
| **Name**        |      |
| **GitHub user** |      |
| **Date**        |      |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W03/W03-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, February 9**. Work that isn't pushed isn't turned in.

---

## Part 1 — Function Overloading

### Question 1 — Which one runs?

Write what each call prints, or **error**.

| Call                     | Prints |
| :----------------------- | :----- |
| `show(7);`               | ...    |
| `show(7.5);`             | ...    |
| `show(7.5f);`            | ...    |
| `show('7');`             | ...    |
| `show(string("seven"));` | ...    |
| `show("seven");`         | ...    |
| `show(7, 3);`            | ...    |
| `show(7L);`              | ...    |

**The one that doesn't compile, and why:** ...

### Question 2

- Compiles? (Y / N) ... Why these can't be overloaded: ...
- One way to get both versions: ...

---

## Part 2 — Operator Overloading

### Question 3 — Member or non-member?

Answer **must be member**, **must be non-member**, or **either** (say which you'd pick), with a reason.

| Expression        | Answer and reason |
| :---------------- | :---------------- |
| `t += 30`         | ...               |
| `30 + t`          | ...               |
| `cout << t`       | ...               |
| `schedule[2]`     | ...               |
| `later - earlier` | ...               |

### Question 4 — Predict the output

- Line 1: `...`
- Line 2: `...`

### Question 5 — Read the design

1. Why `+` is built on `+=`, and why it takes `Time t` by value: ...
2. Why `<<` is a `friend` but `-` isn't, and whether `<<` could avoid it: ...
3. What in Question 4 depends on `<<` returning `out`: ...
4. Why `Time - Time` returns `int`, and why there's no `Time + Time`: ...

### Find the Error

| Case  | Answer                                                                                                  |
| :---: | :------------------------------------------------------------------------------------------------------ |
|   A   | Compiles? ... Which line fails, and why: ... The strange line that *would* compile: ...                 |
|   B   | Which of lines 8 and 9 fails, and why: ... What the `deleted constructor` error says about streams: ... |
|   C   | What's wrong with `start` after line 7: ... Why lines 9 and 10 fail: ... The one-change fix: ...        |

---

## Part 3 — Stream Input and File Streams

### Question 6 — Trace the input

1. The program prints: `...` What happens at the typo: ...
2. Why `9:10` isn't read: ...
3. How many times are read if that line is `24:00`: ... Why `>>` rejects instead of wrapping: ...

---

## Part 4 — Indexing with `operator[]`

### Question 7

1. Why `bus[0] += 10;` leaves `bus[0]` at `6:15` (Case D): ...
2. Why `show(const Schedule&)` fails, and why the class needs two `operator[]`s: ...
3. What happens on `bus[10]`: ...

---

## Part 5 — Conversions and `explicit`

### Case E

- Minutes set by line 4: ... and by line 5: ...
- Lines that stop compiling with `explicit`: ...
- Is that good? ...

### Case F

- Results that make sense, and results that are nonsense: ...
- What happens with `explicit operator int`: ...
- A better design: ...

---

## Part 6 — Comparisons and `<=>`

### Question 8

1. Why Case G says 9:05 isn't later than 8:30, and a fix: ...
2. Why the defaulted `<=>` is correct for `Time`: ...
3. `Time(25, 0) == Time(1, 0)` is ... because: ...

### Question 9 — Write It: `Money`

```cpp
class Money {
public:

private:
    long long cents_ = 0;
};

// non-member operators

```

**What it prints:** `...`

---

## Part 7 — Short Answer

1. **An operator `Time` should not have**, and the rule of thumb:
   ...

2. **Does `friend` break encapsulation?** When to use it, and when to use the public interface instead:
   ...

3. **The general `operator<<` pattern** for a class `X`:

   ```cpp

   ```

4. **When a one-argument constructor should not be `explicit`**, with an example:
   ...
