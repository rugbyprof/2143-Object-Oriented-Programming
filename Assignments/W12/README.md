<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: W12
name: W12
title: Small Python Classes
description: Read, fix, and write a few short Python classes at the computer, with
  tests that tell you when they work
category: Assignments
date_due:
  month: 5
  day: 4
  year: 2027
  hour: 2359
```

</details>

## Worksheet 12 — Small Python Classes

Due **Tuesday, May 4, by 11:59 p.m.** in your course repo, in `Worksheets/W12/`. Quiz 11 (Thu May 6) comes from this sheet. PY01 is due that Tuesday, too, and it uses the same ideas, so **do this one first**. It covers Lessons [1](../../Lectures/Python_OOP_Lessons/Lesson_01.md), [3](../../Lectures/Python_OOP_Lessons/Lesson_03.md), and [6](../../Lectures/Python_OOP_Lessons/Lesson_06.md).

Most of it is code. You'll:

- Read a short class, guess what it prints, and then run it
- Fix a class that has four bugs
- Write a class with a property that checks its value
- Write a small dataclass, and a class that holds a list of them
- Write two tests of your own

The Python you need is on the first page, and it's fine to look things up.

### Get started

You need Python 3.9 or newer, and nothing else. Copy the files into your repo, and run this from that folder:

```bash
python3 -m unittest              # every test (on Windows, use python)
python3 -m unittest -k Q2        # only the tests for Question 2
```

Every test fails at first. When they all pass, you're done with Questions 2 to 5.

| File | What it is |
| :-- | :-- |
| [W12.pdf](./W12.pdf) | The worksheet (3 pages), built from [W12.html](./W12.html) |
| [w12.py](./w12.py) | **Your code goes here.** The docstrings say what each function does |
| [test_w12.py](./test_w12.py) | The tests. Add yours at the bottom |
| [W12-Answers.md](./W12-Answers.md) | A place for the short answers |
