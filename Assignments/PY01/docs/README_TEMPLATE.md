# PY01: Battle Arena in Python

**Name:** Your Name · **Course:** CMPS 2143 · **Date:** Tue May 4, 2027

> Replace every *italic* line with your own writing, then delete these two quote lines.
> Save this as `README.md` in your `PY01` folder. Print it from GitHub's rendered view, and hand it in at class on the due date.

## How to Run It

*The exact commands to run one battle and to run the tests, on your computer. Include your Python version (`python3 --version`).*

## Test Results

```text
paste the end of the output of python3 -m unittest here
```

*List the tests that you wrote, one line each: what it checks, and what bug it would catch.*

## My Team

*What's in `teams/mine.txt`? Paste a few lines from one battle, and explain one attack line: where does every number come from?*

## Discussion

Answer in your own words. A short paragraph for each one is plenty.

1. **Who's guarding `hp`?** In P02, `hp_` was private, and the compiler stopped anybody else from changing it. What does your Python class do about `ana.hp = -900`? What about `ana._hp = 500`? Try both, and explain the difference.
2. **No base class.** Open `dice.py`. `ScriptedDice` isn't derived from `Dice`, but `Battle` works with both. Why? What would C++ have needed?
3. **One value, or many?** What changes if you write `Fighter.attack_die = 12`? What if you write `ana.attack_die = 12`? Try both. What's the closest thing to `attack_die` in C++?
4. **Who owns the fighters?** In P02, a `Team` held `unique_ptr`s. What does your `Party` hold? What would happen if you added the same fighter to two parties, and one of them took damage? Would C++ have let you do that with `unique_ptr`?

## Known Problems

*Anything that doesn't work, or only works partly. "None" is fine if it's true.*
