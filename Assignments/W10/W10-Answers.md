# W10 — Templates & the Standard Library: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W10/W10-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, April 20**. Work that isn't pushed isn't turned in.

---

## Part 1 — Function Templates

### Question 1 — What is T?

| Call | T | Result |
| :-- | :-- | :-- |
| `larger(3, 7)` | `int` | `7` |
| `larger(2.5, 1.5)` | ... | ... |
| `larger(3, 2.5)` | ... | ... |
| `larger<double>(3, 2.5)` | ... | ... |
| `larger(std::string("fig"), std::string("apple"))` | ... | ... |
| `larger('a', 'B')` | ... | ... |

1. Why one of them fails: ...
2. Functions the compiler writes: ...
3. Why the template is better: ...

### Question 2 — Write It: countMatches

```cpp

```

1. The operator that `T` needs: ... · For `{3, 7, 3, 1, 3}` and `3`: ...
2. Why `countMatches(words, "fig")` doesn't compile: ... · A call that does: ...

### Cases A and B

| Case | Answer |
| :-- | :-- |
| A | What `T` is, and what `b > a` compares: ... The fix: ... |
| B | What's missing, and where it goes: ... |

```cpp
// Case B: write what's missing

```

### Question 3 — When is it checked?

1. Does the mistake matter? ... · Why or why not: ...

---

## Part 2 — Class Templates

### Question 4 — Does it compile?

| Line | Compiles? (y / n) |
| :-- | :-- |
| `Stack s;` | ... |
| `Stack<std::string> c;` | ... |
| `a.push("hi");` | ... |
| `a = c;` | ... |
| `Stack<Stack<int>> d;` | ... |
| `std::vector<Stack> v;` | ... |

1. After `a.push(2.7);`, `a.top()` returns: ...
2. Both stacks in one vector? ... · Why or why not: ...

### Question 5 — Write It: pop and top

```cpp

```

### Question 6 — Predict

**It prints:** `...`

**What would go wrong if `pop` returned a `const T&`:** ...

### Case C — It worked for every other class

**What the compiler needs to see, which file is missing it, and the fix:** ...

### Question 7 — You've been using them all along

1. `std::vector<int>` is: ... · `make_unique` is: ...

### Question 8 — Template or virtual?

| Situation | template or virtual |
| :-- | :-- |
| A `Pair` that holds any two values of the same type | ... |
| One vector that holds circles, squares, and triangles | ... |
| A `swapValues` function for two of anything | ... |
| The user picks a price rule while the program runs | ... |

1. A base class in common? ... · What they need instead: ...
2. Can a template do that? ... · Why or why not: ...

---

## Part 3 — Containers and Iterators

### Question 9 — Which container?

| Job | vector, map, or set |
| :-- | :-- |
| The lines of a text file, in order | ... |
| A price for each product name | ... |
| Every different word in a book, in alphabetical order | ... |
| The scores from one game | ... |
| How many times each word appears in a book | ... |

1. What you give up with `std::unordered_map`: ...

### Question 10 — Count the words

**It prints:** `...`

**Why `counts[w]++` works the first time:** ...

1. Size before: ... · After: ... · What they should write instead: ...

### Question 11 — Where does it point?

| Expression | Value |
| :-- | :-- |
| `*v.begin()` | ... |
| `*(v.begin() + 2)` | ... |
| `*(v.end() - 1)` | ... |
| `v.end() - v.begin()` | ... |
| `std::find(v.begin(), v.end(), 16) - v.begin()` | ... |
| `std::find(v.begin(), v.end(), 99) == v.end()` | ... |

### Cases D and E

| Case | Answer |
| :-- | :-- |
| D | Why it goes wrong: ... The check that's missing: ... |
| E | What `push_back` might do to the old array: ... The fix: ... |

---

## Part 4 — Algorithms and Lambdas

### Question 12 — One line at a time

Start with `{5, 2, 9, 4, 7}`, and run the lines in order.

| Line | Result |
| :-- | :-- |
| `std::sort` | ... |
| `std::count_if`, with `x > 4` | ... |
| `*std::find_if`, with `x > 5` | ... |
| `std::accumulate` | ... |
| `std::sort`, with `a > b` | ... |

### Case F — It skips one

**What's left, and why:** ...

```cpp
// one line that does it right

```

### Question 13 — What goes in the brackets?

**It prints:** `...` · **Why they're different:** ...

1. Why `[]` doesn't compile: ...
2. The safe kind of capture, and why: ...

---

## Part 5 — Your Own Types in Containers

### Question 14 — Write It: sort, count, find

```cpp
void sortByPages(std::vector<Book>& books) {

}

int countLong(const std::vector<Book>& books, int minPages) {

}

const Book* findBook(const std::vector<Book>& books, const std::string& title) {

}
```

### Question 15 — Check your lambda

1. The titles, in order: ...
2. `countLong(books, 412)` returns: ...
3. For two books that are the same, it should return: ... · Why `<=` is a mistake: ...

### Case G — A set of books

**What a `set` has to do that a `vector` doesn't:** ...

```cpp

```

---

## Part 6 — Short Answer

1. **What the compiler does with a template, and with `Stack<int>` and `Stack<double>`:**
   ...

2. **Templates and virtual functions:**
   ...

3. **How iterators make one `std::sort` possible:**
   ...

4. **Why `std::count_if` is often better than your own loop:**
   ...
