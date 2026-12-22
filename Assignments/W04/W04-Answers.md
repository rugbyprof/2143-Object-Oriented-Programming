# W04 — Lifetime & Copy Semantics: Answers

|                 |     |
| :-------------- | :-- |
| **Name**        |     |
| **GitHub user** |     |
| **Date**        |     |

**How to use this file**

1. Copy this file into your course repo as `Worksheets/W04/W04-Answers.md`.
2. Replace every `...` with your answer. Leave the questions and headings alone so your answers are easy to find.
3. Put code answers inside the ` ```cpp ` blocks. If you compiled and ran your code, say so.
4. Run `git add`, `git commit`, and `git push` by **11:59 p.m. Tuesday, February 23**. Work that isn't pushed isn't turned in.

---

## Part 1 — Stack, Heap, and Object Lifetime

### Question 1 — Trace the lifetimes

**Complete output:** `...`

1. Why `-c` is printed before `-b`: ...
2. The object that never prints its `-`, what that bug is called, and whether the memory comes back: ...
3. What happens to `h` at the end of `main`, and what does not happen: ...

### Question 2 — Where does it live?

Write **stack**, **heap**, or **static**, and when it's destroyed.

| Object                     | Where | Destroyed when? |
| :------------------------- | :---- | :-------------- |
| `a`                        | ...   | ...             |
| `g`                        | ...   | ...             |
| `h` (the pointer itself)   | ...   | ...             |
| `*h` (the `Tracer`)        | ...   | ...             |
| `*lost`                    | ...   | ...             |
| the `name_` member in `*h` | ...   | ...             |

---

## Part 2 — `new` and `delete`

| Case | Answer                                                                         |
| :--: | :----------------------------------------------------------------------------- |
|  A   | The bug when `count` is 0: ... The bug clang warns about: ... Your fixes: ...  |
|  B   | Line 5: ... Line 6: ... Line 7: ... Why `p = nullptr` didn't make it safe: ... |
|  C   | Why it's a bug even though it printed 9: ... Fix 1: ... Fix 2: ...             |

---

## Part 3 — Destructors

### Question 3

1. Why W01's `Stack` didn't need a destructor, and what the loop does without one: ...
2. Why the destructor doesn't need `data_ = nullptr`: ...
3. Why `capacity_` is uninitialized even though it's listed first: ...

### Question 4 — Write It: `grow()`

```cpp
void Stack::grow() {

}
```

1. What goes wrong if `delete[] data_;` comes before the copy loop: ...
2. After `Stack s(2);` and five pushes: `s.size()` is ... and `s.capacity()` is ...

---

## Part 4 — Shallow vs. Deep Copy

### Question 5 — Draw the memory

Draw `a`, `b`, and the heap array right after line 4 of Case D. Text boxes and arrows are fine, or put a photo of your drawing in the folder and link it here.

**Shallow (the compiler's copy):**

```text

```

**Deep (a correct copy):**

```text

```

1. The program prints `...` Why `b.pop` gives 7, and what a deep copy would print: ...
2. What happens at line 10, and why: ...
3. What happens to `a.data_` if `b` grows: ...

---

## Part 5 — The Copy Constructor and Copy Assignment

### Question 6 — Which one runs?

Write **constructor**, **copy constructor**, **copy assignment**, or **none**.

| Line                       | Runs |
| :------------------------- | :--- |
| `Stack a(4);`              | ...  |
| `Stack b = a;`             | ...  |
| `Stack c(a);`              | ...  |
| `c = b;`                   | ...  |
| `Stack d;`                 | ...  |
| `d = c = a;`               | ...  |
| `byValue(a);`              | ...  |
| `byRef(a);`                | ...  |
| `Stack* p = &a;`           | ...  |
| `Stack* q = new Stack(a);` | ...  |

**The destructor `byValue(a)` runs, and why a shallow copy would be a disaster:** ...

### Question 7 — Read the design

1. Why the copy constructor never calls `delete[]`, but copy assignment does: ...
2. The line in Question 6 that depends on `return *this;`: ...

### Find the Error

| Case | Answer                                                                           |
| :--: | :------------------------------------------------------------------------------- |
|  E   | Compiles? ... Why the parameter must be a reference: ...                         |
|  F   | The line that doesn't compile, and why: ... What happens to `c`'s old array: ... |
|  G   | What `other.data_` points to when the loop runs: ... Fix 1: ... Fix 2: ...       |

---

## Part 6 — The Rule of Three

### Question 8 — Which classes need the Big Three?

| Class        | Yes / No | Reason |
| :----------- | :------: | :----- |
| `Time`       |   ...    | ...    |
| `Stack`      |   ...    | ...    |
| `Schedule`   |   ...    | ...    |
| `Cursor`     |   ...    | ...    |
| `Connection` |   ...    | ...    |

### Question 9 — Write It: `Playlist`

```cpp
class Playlist {
public:
    explicit Playlist(int count)
        : songs_(new std::string[count]),
          count_(count) {
    }
    std::string& operator[](int i) {
        return songs_[i];
    }
    int count() const {
        return count_;
    }

    // destructor

    // copy constructor

    // copy assignment

private:
    std::string* songs_;
    int count_;
};
```

**What it prints:** `...`

---

## Part 7 — Short Answer

1. **What it means to own a pointer**, and a pointer member the class should not delete:
   ...

2. **Memory leak vs. dangling pointer**, and which is more dangerous:
   ...

3. **Why a `std::vector` member is the better design** when you can use it:
   ...

4. **What each call to `void print(Stack s)` costs**, and the better signature:
   ...
