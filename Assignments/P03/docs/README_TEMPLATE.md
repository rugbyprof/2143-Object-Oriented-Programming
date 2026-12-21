# P03 — Image Tool, Part 2

**Name:** Your Name · **Course:** CMPS 2143 · **Date:** Thu May 6, 2027

> Replace every *italic* line with your own writing, then delete these quote lines.
> Print this from GitHub's rendered view and hand it in at class on the due date.

## Overview

*Two or three sentences: what `imgtool` does now, and how P03's design differs from P01's.*

## Build and Run

*Exact commands to configure, build, run, and test, for your operating system.*

```bash
cmake -S . -B build
cmake --build build
./build/imgtool images/my_82_jeep.png out.png --preset sketch
./build/imgtool --test
```

### Filters and Presets

*A table of every option your program accepts (long form, short form, value, what it does), then every preset and its steps.*

### My Preset

*Its name, its steps, what look you were going for, and a command that shows it off.*

## Examples

*Five commands, each with its output: at least two with kernels, one with your preset, and one that nests a preset between other filters.*

```text
$ ./build/imgtool ...
...
```

## Test Results

```text
paste the output of ./build/imgtool --test here (at least the summary line)
```

*List the tests you wrote, one line each: what each one checks and why it matters.*

## Discussion

Answer in your own words. A short paragraph each is plenty. Use code from *your* program where it helps.

1. **Slicing and ownership.** Why does `Pipeline` hold `std::vector<std::unique_ptr<Filter>>` instead of `std::vector<Filter>`, or `std::vector<Filter*>`? Explain object slicing and what `unique_ptr` saves you from writing.
2. **Template Method.** What does `PixelFilter` save each adjustment class from writing? Why is `apply()` marked `final`?
3. **Adapter.** Why does `KernelFilter` exist, instead of making `Kernel` itself derive from `Filter`?
4. **Composite.** Draw or describe the tree of objects that `-b 20 --preset sketch -r 90` builds. Which `apply()` calls happen, in what order?
5. **Open/Closed.** List every file you created or changed to add Sobel. Which files did you *not* have to touch, and why does that matter?
6. **Convolution.** In your own words, what does `sharpen`'s weight grid do to a pixel that's brighter than its neighbors? What does clamp-to-edge do at the border, and what would go wrong without it?
7. **Templates.** `Matrix<Color>` and `Matrix<double>` come from one template. What does the compiler do with it, and why must its code live in a header?
8. **P01 vs. P03.** Compare adding one new adjustment in P01 and in P03: which files change in each? Which design would you rather maintain, and why?

## Known Problems

*Anything that doesn't work, or works only partly. "None" is fine if it's true.*
