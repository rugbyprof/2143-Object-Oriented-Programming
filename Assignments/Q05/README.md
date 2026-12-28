<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: Q05
name: Q05
title: Move Semantics
description: Fifth quiz, from Worksheet 05
category: Assignments
date_due:
  month: 3
  day: 4
  year: 2027
  hour: 1350
```

</details>

## Quiz 05 — Move Semantics

Given in class on **Thursday, March 4**, in the last 10–15 minutes. It's one page, worth 20 points, and closed book. Every question is a variant of a question from [Worksheet 05](../W05/README.md), which was due Tuesday, March 2.

### What to study from Worksheet 05

- **Q7:** which function runs on each line: copy or move, constructor or assignment
- **Cases C and G, and Q8 (with Case H):** spotting what goes wrong with a move constructor, with a deleted copy, and with a class that has no move functions
- **Q4, Q11, and Part 6:** predicting what's left after a move, what `std::move` really does, and the Rule of Zero
- **Q6 and Q10:** writing a move constructor and a move assignment that don't copy, don't leak, and are safe when an object is moved to itself

Names and numbers on the quiz differ from the worksheet, so understand the answers rather than memorizing them.

The blank quiz and key are posted after the quiz is given.
