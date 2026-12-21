# P01 — Image Tool, Part 1

**Name:** Your Name · **Course:** CMPS 2143 · **Date:** Tue Mar 30, 2027

> Replace every *italic* line with your own writing, then delete these quote lines.
> Print this from GitHub's rendered view and hand it in at class on the due date.

## Overview

*Two or three sentences: what `imgtool` does, in your own words.*

## Build and Run

*Exact commands to configure, build, run, and test, for your operating system. Assume the reader has just cloned your repo and has a compiler and CMake.*

```bash
cmake -S . -B build
cmake --build build
./build/imgtool images/Hulda.png out.png --sepia
./build/imgtool --test
```

### Options

*A table of every option your program accepts: long form, short form, value, and what it does.*

## Examples

*Five commands, each with its output. At least two must use the same operations in a different order, and at least two must produce errors.*

```text
$ ./build/imgtool ...
...
```

*After the two different-order examples: why do the results differ? Look at the actual images.*

## Test Results

```text
paste the output of ./build/imgtool --test here (at least the summary line)
```

*List the tests you wrote, one line each: what each one checks and why it matters.*

## Discussion

Answer in your own words. A short paragraph each is plenty. Use code from *your* program where it helps.

1. **Invariants.** What is `Image`'s invariant? Name the code that protects it, and explain what would go wrong if `width_` were public.
2. **RAII.** In `Image::load`, suppose you called `stbi_image_free` by hand at the end, and an exception was thrown in between. What happens to the buffer? How does the `unique_ptr` prevent that?
3. **Clamping.** `Color` clamps in its constructor. Run `-b 100 -b -100` on a photo: is the result the original image? Explain what you see and why. What does the invariant buy in exchange?
4. **`operator[]` returns `int`, not `int&`.** Why? What could a caller do with an `int&` that would break `Color`'s invariant?
5. **Static factories.** `Args::parse()` and `Image::load()` are both static factory methods, and `Args` has a private constructor. What does each one guarantee that a public constructor couldn't do as cleanly?
6. **A formula.** Pick one adjustment (sepia, contrast, or gamma). Explain in plain words what the formula does to a dark pixel and to a bright pixel, and show a command that demonstrates it.
7. **Looking ahead.** Look at `applyOperation` in `main.cpp`. What three places must change to add a new adjustment, such as a "posterize" option? Why is that a problem as a program grows?

## Known Problems

*Anything that doesn't work, or works only partly. "None" is fine if it's true.*
