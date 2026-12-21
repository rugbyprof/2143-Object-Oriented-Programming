<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: P03
name: P03
title: Image Tool, Part 2 — Filters, Templates, and Kernels
description: Filter class hierarchy and polymorphic pipeline, a Matrix<T> class template,
  convolution kernels and Sobel edge detection; Strategy, Template Method, Adapter,
  Composite, and Factory patterns; unit tests
category: Assignments
date_due:
  month: 5
  day: 6
  year: 2027
  hour: 2359
```

</details>


# P03 — Image Tool, Part 2: Filters, Templates, and Kernels

**Assigned:** Thu Apr 15 · **Due:** Thu May 6, 2027
**Submit:** a printed copy of your README in class on Thu May 6, **and** your code and README pushed to your repo by **11:59 p.m.** that day.

## Overview

In P01, every adjustment was a member function of `Image`, and `main` picked one with an `if`/`else` chain. To add one more operation you had to edit **three** places: `Args`, `Image`, and `main`. P03 fixes that design, then uses it to add the image-processing operations that real photo software is built on:

|         Original          | `-p sketch` (your Sobel edge detector + 2 filters) |
| :-----------------------: | :------------------------------------------------: |
| ![](docs/images/jeep.jpg) |          ![](docs/images/jeep_sketch.jpg)          |

|           Original            |         `-p vintage`         |         `-m` emboss         |        `-r 90 -h`        |
| :---------------------------: | :--------------------------: | :-------------------------: | :----------------------: |
| ![](docs/images/original.jpg) | ![](docs/images/vintage.jpg) | ![](docs/images/emboss.jpg) | ![](docs/images/rot.jpg) |

Every operation becomes a **class**, and a `Pipeline` runs them in order:

```text
                          ┌──────────────────────┐
                          │   Filter (abstract)  │  apply(Grid&) = 0,  name() = 0
                          └──────────┬───────────┘
     ┌──────────────────┬────────────┼──────────────┬──────────────┬──────────────┐
PixelFilter          FlipH, FlipV  KernelFilter    Sobel         Pipeline
apply() written once  Rotate       (Adapter for    (YOU, from    (is a Filter AND
transform() = 0                    a Kernel)       scratch)      holds Filters: Composite)
     │
Grayscale  Sepia  Invert  Brighten  Contrast  Gamma

FilterFactory:  "rotate" ──▶ make_unique<Rotate>(90)     (a registry of Creators)
Matrix<T>:      Matrix<Color> is the image;  Matrix<double> is a kernel or one channel
```

**OOP ideas in this program:** inheritance (three levels deep), abstract classes and pure virtual functions, virtual destructors, `override` and `final`, run-time polymorphism, object slicing, ownership with `std::unique_ptr`, class templates, member templates, function templates, lambdas and `std::function`, `std::map`, unit testing.

**Design patterns:** **Strategy** (each filter is an interchangeable algorithm), **Template Method** (`PixelFilter`), **Adapter** (`KernelFilter`), **Composite** (`Pipeline`), **Factory** (`FilterFactory`).

---

## What Carried Over From P01

| P01                                                       | P03                                                                                                |
| --------------------------------------------------------- | -------------------------------------------------------------------------------------------------- |
| `Color`                                                   | Provided (the P01 solution), unchanged                                                             |
| `Image` with a `vector<Color>` and six adjustment members | Provided, now built on **your** `Matrix<Color>`; the six adjustments moved out into filter classes |
| `Args`                                                    | Provided with every new option. You add one: `--sobel`                                             |
| `applyOperation`'s `if`/`else` chain in `main`            | **Gone.** `main` asks the factory for each filter                                                  |
| `Console`, `Platform`, `Test.h`, `stb_impl.cpp`           | Provided, unchanged                                                                                |

### The Open/Closed Principle

A design should be **open for extension** (you can add a new filter by writing a new class) but **closed for modification** (`Image`, `Pipeline`, and `main` never change when you do). By the end of P03, adding a filter touches exactly three things: **the new class, one line in the factory, and one option in `Args`**. You'll prove it in Part 7 by adding Sobel edge detection without touching anything else.

---

## Project Structure

```
P03/
├── CMakeLists.txt                ← provided
├── src/
│   ├── main.cpp                  ← provided, do not modify
│   ├── Matrix.h                  ← YOU (Part 1): the class template
│   ├── Color.h / Color.cpp       ← provided (P01 solution)
│   ├── Image.h / Image.cpp       ← provided, do not modify (uses Matrix<Color>)
│   ├── Filter.h                  ← provided, do not modify: the abstract base class
│   ├── PixelFilter.h             ← provided, do not modify: Template Method
│   ├── Adjust.h                  ← provided: the six adjustment classes
│   ├── Adjust.cpp                ← YOU (Part 2): port the P01 formulas (Brighten is done)
│   ├── Geometry.h                ← provided: FlipH, FlipV, Rotate
│   ├── Geometry.cpp              ← YOU (Part 3): FlipH and Rotate (FlipV is done)
│   ├── Kernel.h                  ← provided
│   ├── Kernel.cpp                ← YOU (Part 4): convolution and named kernels
│   ├── KernelFilter.h / .cpp     ← provided: the Adapter, study it
│   ├── Pipeline.h                ← provided, do not modify
│   ├── Pipeline.cpp              ← YOU (Part 5)
│   ├── FilterFactory.h           ← provided
│   ├── FilterFactory.cpp         ← YOU (Part 6): registry, presets, create()
│   ├── Sobel.h / Sobel.cpp       ← YOU write BOTH, from scratch (Part 7)
│   ├── Args.h / Args.cpp         ← provided; YOU add --sobel (Part 7)
│   ├── Operation.h, Console.h, Platform.*, stb_impl.cpp   ← provided
│   └── Test.h, Tests.h, Tests.cpp  ← provided tests + YOUR tests
├── include/, images/             ← same as P01 (images/test/expected/ has new results)
└── docs/README_TEMPLATE.md       ← the outline for YOUR README
```

---

## Build, Run, Test

Same as P01, from the `P03/` folder:

```bash
cmake -S . -B build
cmake --build build
./build/imgtool --test
./build/imgtool images/my_82_jeep.png out.png --preset sketch --open
```

`CMakeLists.txt` compiles every `.cpp` in `src/`. **When you add `Sobel.cpp`, re-run the configure step** (`cmake -S . -B build`).

The starter builds, and `--test` runs with most tests failing: that's your checklist.

> **Do Part 1 first.** `Image` stores its pixels in your `Matrix<Color>`. Until `forEach` and the rest of `Matrix` work, every image loads as black and almost every test fails.

### Suggested schedule

| By         | Have done                                                              |
| ---------- | ---------------------------------------------------------------------- |
| Tue Apr 20 | Part 1 (`Matrix`) and Part 2 (pixel filters): those tests pass         |
| Thu Apr 22 | Part 3 (geometry) and Part 4 (kernels)                                 |
| Tue Apr 27 | Part 5 (`Pipeline`) and Part 6 (factory). The command line works again |
| Thu Apr 29 | *Exam 3*                                                               |
| Tue May 4  | Part 7 (Sobel); every provided test passes, golden images included     |
| Thu May 6  | Your tests and your README: printed for class, pushed by 11:59 p.m.    |

---

## Part 1 — `Matrix<T>` (finish `Matrix.h`)

```cpp
template <typename T>
class Matrix {
public:
    Matrix() = default;
    Matrix(int rows, int cols, const T& fill = T{});
    Matrix(int rows, int cols, std::initializer_list<T> values);   // row by row

    int rows() const;  int cols() const;  bool empty() const;
    T& at(int r, int c);            // bounds-checked: throws std::out_of_range
    T& operator()(int r, int c);    // unchecked, for tight loops
    // (plus const versions)

    template <typename F> void forEach(F f);    // f(element) on every element
    bool operator==(const Matrix&) const;  bool operator!=(const Matrix&) const;
    begin(), end()                              // so  for (const T& x : m)  works
private:
    int rows_ = 0, cols_ = 0;
    std::vector<T> data_;                       // (r, c) at data_[r * cols_ + c]
};
```

The fill constructor, `rows()`, `cols()`, and `operator()` are done as examples. You write the rest: the `initializer_list` constructor's checks, `empty`, `checkIndex` and both `at`s, `forEach`, `==`, and the `operator<<` function template.

It's the same row-major storage as your P01 `Image`, now written **once** for any element type. The image is a `Matrix<Color>`. A kernel's weights, and one color channel during convolution, are `Matrix<double>`s.

**Why is it all in a header?** The compiler writes the real `Matrix<Color>` and `Matrix<double>` classes from the template wherever they're used, so it needs the complete definitions in every `.cpp` that uses a `Matrix`. Templates live in headers.

**Out-of-class syntax.** Every definition below the class repeats the template header:

```cpp
template <typename T>
T& Matrix<T>::at(int r, int c) { ... }
```

`forEach` is a template *inside* a template, so it needs two headers:

```cpp
template <typename T>
template <typename F>
void Matrix<T>::forEach(F f) { ... }
```

`F` can be a lambda, a function pointer, or anything callable: `m.forEach([](int& x) { x *= 2; });`.

`operator<<` prints one row per line, with no newline after the last row:

```
[1, 2, 3]
[4, 5, 6]
```

It works for any `T` that has its own `operator<<`, so a `Matrix<Color>` prints `rgb(...)` values with no extra code. Templates are checked when they're *used*: a `Matrix<SomethingWithoutOperatorLessLess>` compiles fine until you try to print one.

---

## Part 2 — Pixel Filters (finish `Adjust.cpp`)

Every P01 adjustment had the same loop, `for (Color& c : pixels_) c = formula(c);`. Only the formula changed. `PixelFilter` (provided) writes that loop **once**:

```cpp
class PixelFilter : public Filter {
public:
    void apply(Grid& pixels) final {
        pixels.forEach([this](Color& c) { c = transform(c); });
    }
protected:
    virtual Color transform(const Color& c) const = 0;   // the formula
};
```

Each adjustment class overrides only `transform()`. A base class that fixes the steps of an algorithm and lets derived classes fill in one step is the **Template Method** pattern. (The design-pattern word "template" has nothing to do with C++ templates.)

- `final` means no class further down can override `apply()` again.
- `protected` means only `PixelFilter` and its derived classes can call `transform()`.
- The `[this]` capture lets the lambda call the object's own `transform()`, a *virtual* call that runs `Sepia::transform` or `Gamma::transform` as appropriate.

**Read `Brighten` first** (complete in `Adjust.cpp`). Then port your P01 formulas, with the same rounding rule:

| Class       | `transform(c)`               | Constructor                                                                                                                |
| ----------- | ---------------------------- | -------------------------------------------------------------------------------------------------------------------------- |
| `Grayscale` | `Color::gray(c.luminance())` |                                                                                                                            |
| `Sepia`     | the sepia matrix             |                                                                                                                            |
| `Invert`    | `255 − c`                    |                                                                                                                            |
| `Contrast`  | `F(c − 128) + 128`           | throw `std::invalid_argument` unless the amount is in [-255, 255]; compute `factor_` **once**                              |
| `Gamma`     | `table_[channel]`            | throw `std::invalid_argument` if γ ≤ 0; fill the 256-entry lookup table **once**: `table_[v] = round(255 · (v/255)^(1/γ))` |

Notice what moved where: the work that's the same for every pixel (the contrast factor, the gamma table) happens once, in the **constructor**, and is stored in a data member. `transform()` runs hundreds of thousands of times, so it stays cheap. The `name()` functions are provided.

---

## Part 3 — Geometry (finish `Geometry.cpp`)

These filters *move* pixels instead of changing their colors, so they derive from `Filter` directly. **Read `FlipV` first** (complete).

**FlipH:** in each row, swap column `c` with column `w−1−c`, for `c < w/2` only. Going past the middle swaps everything back.

**Rotate:** clockwise. The constructor throws `std::invalid_argument` unless the degrees are 0, 90, 180, or 270. (`Args` already checks, but a class should protect its own rules.)

| Degrees | Result size         | Mapping (`old` is `pixels`, `H` rows × `W` cols) |
| ------- | ------------------- | ------------------------------------------------ |
| 0       | unchanged           | nothing to do                                    |
| 90      | **W rows × H cols** | `result(c, H−1−r) = old(r, c)`                   |
| 180     | unchanged           | `result(H−1−r, W−1−c) = old(r, c)`               |
| 270     | **W rows × H cols** | `result(W−1−c, r) = old(r, c)`                   |

Build `Grid result(rows, cols);`, fill it, then `pixels = std::move(result);`. After a 90° turn the image's width and height swap, and `Image::width()` follows automatically, because it asks the matrix instead of storing its own copy.

These must produce byte-identical files (`cmp a.png b.png` prints nothing; on Windows, `fc /b a.png b.png`):

```bash
./build/imgtool images/Hulda.png a.png
./build/imgtool images/Hulda.png b.png -r 90 -r 90 -r 90 -r 90    # same as a
./build/imgtool images/Hulda.png c.png -h -h                      # same as a
```

---

## Part 4 — Kernels and Convolution (finish `Kernel.cpp`)

Blur, sharpen, emboss, and edge detection are all **one** algorithm with different numbers. **Convolution** replaces every value with a weighted sum of its neighborhood. For a 3 × 3 kernel `K`:

```
             1    1
out(r, c) =  Σ    Σ   K(i+1, j+1) · in(r+i, c+j)
            i=-1 j=-1
```

In words: center the kernel on `(r, c)`, multiply each of the 9 weights by the value under it, and add the 9 products. For a larger kernel with radius `k = size/2`, `i` and `j` run from `−k` to `k`.

**The edge rule ("clamp to edge"):** at the border, some neighbors fall outside the matrix. Use the nearest edge value instead: clamp the row to `[0, rows−1]` and the column to `[0, cols−1]` (`std::clamp`). Real image libraries offer this as one of their border modes.

> Mathematicians would call this loop *correlation*: true convolution flips the kernel first. For symmetric kernels it makes no difference, and image-processing libraries usually use the loop above, so we do too.

### What you write

- **Constructor:** throw `std::invalid_argument` unless the matrix is square, with an odd size of at least 3. A kernel needs a center.
- **`sum()`:** add every weight (a range-for over the matrix works, thanks to `begin`/`end`).
- **`convolve(input)`:** the formula above. It returns a **new** `Matrix<double>` of the same size. Never write into the matrix you're reading from: later sums would use values you'd already changed.
- **`operator<<`:** one line, reusing `Matrix`'s `operator<<`.
- **The named kernels** (`identity` is done):

| Kernel         | Weights (row by row)          | Sum | Effect                                   |
| -------------- | ----------------------------- | --- | ---------------------------------------- |
| `identity`     | `0 0 0 / 0 1 0 / 0 0 0`       | 1   | no change                                |
| `boxBlur`      | all `1/9`                     | 1   | average of the 9 neighbors               |
| `gaussianBlur` | `1 2 1 / 2 4 2 / 1 2 1`, ÷ 16 | 1   | smoother blur: near neighbors count more |
| `sharpen`      | `0 −1 0 / −1 5 −1 / 0 −1 0`   | 1   | exaggerates differences from neighbors   |
| `emboss`       | `−2 −1 0 / −1 1 1 / 0 1 2`    | 1   | raised-relief look, lit from one corner  |
| `sobelX`       | `−1 0 1 / −2 0 2 / −1 0 1`    | 0   | how fast brightness changes left → right |
| `sobelY`       | `−1 −2 −1 / 0 0 0 / 1 2 1`    | 0   | how fast brightness changes top → bottom |

A sum of 1 keeps the overall brightness. A sum of 0 turns flat areas black, because only *changes* survive. The Gaussian weights are the binomial approximation of a Gaussian (bell-curve) blur, the standard 3 × 3 version. For `gaussianBlur`, build the integer grid, then `forEach` to divide each weight by 16.

### Study: `KernelFilter`, the Adapter (provided)

A `Kernel` is just numbers. It knows nothing about `Color`s or filters, and it shouldn't. `KernelFilter` **adapts** a kernel to the `Filter` interface:

1. **split** the image into three `Matrix<double>`s (red, green, blue),
2. **convolve** each one with the kernel,
3. **merge** them back into `Color`s, rounding and clamping **once**, at the end.

Clamping partway through would be wrong: sharpen's `−1` weights would push sums below zero, and those negatives have to be added up before any clamping. A class that converts one interface into another is the **Adapter** pattern. Every kernel plugs into the pipeline without changing `Kernel` or `Pipeline`:

```cpp
std::make_unique<KernelFilter>(Kernel::sharpen(), "sharpen")
```

---

## Part 5 — `Pipeline` (implement `Pipeline.cpp`)

```cpp
void add(std::unique_ptr<Filter> f);   // take ownership; ignore nullptr
void apply(Grid& pixels) override;     // every filter, in order
std::string steps() const;             // "rotate(90) -> grayscale"   or   "(none)"
std::string name() const override;     // label[steps]:  "sketch[grayscale -> sobel -> invert]"
```

### Ownership: `std::vector<std::unique_ptr<Filter>>`

- **Why pointers?** The vector holds *different* types. A `vector<Filter>` can't: `Filter` is abstract, and a `Rotate` copied into a `Filter`-sized slot would be **sliced** down to just its `Filter` part. A pointer to the base class can point at any derived object, and the virtual call runs the right `apply()`.
- **Why `unique_ptr`?** With raw `Filter*`, `Pipeline` would need a destructor that `delete`s every filter, *and* the Rule of Three, because copying a `Pipeline` would copy the pointers and both copies would delete the same filters. A `unique_ptr` deletes automatically and **can't be copied**, so that bug can't compile. `Pipeline` has no destructor at all (Rule of Zero again).
- A `unique_ptr` can only be **moved**: `filters_.push_back(std::move(f));`.
- Loop with `for (const auto& f : filters_)`. Without the `&`, the loop would try to *copy* each `unique_ptr`, which won't compile.

### Composite: pipelines inside pipelines

`Pipeline` **is a** `Filter`, so a `Pipeline` can be added to another `Pipeline`. Code that runs filters can't tell one filter from a whole group of them, and doesn't need to. That's the **Composite** pattern.

`name()` nests naturally, because each child's `name()` is a virtual call, and a child pipeline's `name()` includes *its* steps:

```text
Filters: brighten(20) -> sketch[grayscale -> sobel -> invert] -> rotate(90)
```

---

## Part 6 — `FilterFactory`: Registry and Presets (finish `FilterFactory.cpp`)

`main.cpp` builds the whole pipeline without naming a single filter class:

```cpp
for (const Operation& op : args.order)
    pipeline.add(FilterFactory::create(op));
```

The factory is a **registry**: a `std::map` from a name to a **Creator**, a small function that builds that filter:

```cpp
using Creator = std::function<std::unique_ptr<Filter>(const Operation&)>;

static const std::map<std::string, Creator> table = {
    {"brighten", [](const Operation& op) {
         return std::make_unique<Brighten>(static_cast<int>(op.value)); }},
    {"blur", [](const Operation&) {
         return std::make_unique<KernelFilter>(Kernel::boxBlur(), "blur"); }},
    // TODO: the rest
};
```

- Each Creator is a **lambda**. `std::function` can hold any callable with that signature.
- `make_unique<Brighten>(…)` returns a `unique_ptr<Brighten>`, which converts to `unique_ptr<Filter>` automatically: the derived-to-base conversion, applied to smart pointers.
- `static` inside a function means the table is built once, the first time `registry()` runs.

**Register** grayscale, sepia, invert, contrast, gamma, flipH, flipV, rotate, gaussian, sharpen, and emboss (and sobel, in Part 7). Names must match the `Operation` names that `Args` produces.

**`create(op)`:** find `op.name` in the table. If it isn't there, throw `std::invalid_argument("no filter named '...'")`. Otherwise call the Creator: `return it->second(op);`.

> The factory takes an `Operation`, not all of `Args`. It doesn't need file names or `--open`, so it shouldn't see them. Depend on the smallest thing that does the job.

### Presets

A preset is a named pipeline: `--preset vintage`. Write the `preset(label, steps)` helper. It returns a **Creator** that builds a `Pipeline` named `label` and adds `FilterFactory::create(step)` for each step. The lambda must capture `label` and `steps` **by value**: it runs long after `preset()` has returned and its parameters are gone. Capturing by reference would leave it pointing at destroyed objects.

| Preset    | Steps                              | Provided?                           |
| --------- | ---------------------------------- | ----------------------------------- |
| `sketch`  | grayscale → sobel → invert         | registered (needs your Sobel)       |
| `vintage` | sepia → contrast(−30) → gamma(1.3) | registered                          |
| *yours*   | at least 3 steps, your design      | **YOU**: describe it in your README |

An unknown preset (`--preset nope`) must print `Error: no filter named 'nope'`. Your `create()` already handles that.

---

## Part 7 — Sobel Edge Detection, From Scratch

The **Sobel operator** (Irwin Sobel and Gary Feldman, 1968) is one of the oldest and most used edge detectors in computer vision. Edges are places where brightness changes quickly. Sobel measures that change in two directions and combines them:

```
L  = luminance of each pixel                 (a Matrix<double>)
Gx = sobelX convolved with L                 (change left → right)
Gy = sobelY convolved with L                 (change top → bottom)
G  = sqrt(Gx² + Gy²)                         (gradient magnitude: Pythagoras)
each pixel becomes  Color::gray(round(G))    (Color clamps anything above 255)
```

Flat areas give `G ≈ 0` (black), and sharp edges give large `G` (white). Your `convolve` does all the hard work, twice.

**Write `Sobel.h` and `Sobel.cpp` yourself.** `Sobel` derives from `Filter` (not `PixelFilter`: why not?), overrides `apply` and `name`, and `name()` returns `"sobel"`. Then wire it in:

1. **Args:** `--sobel` / `-e` pushes `{"sobel", 0}` onto `args.order` (one `else if` in `Args.cpp`).
2. **Factory:** `#include "Sobel.h"` and one line in the registry.
3. **Re-run** `cmake -S . -B build` so CMake sees the new `.cpp`.

`main.cpp`, `Pipeline`, `Filter`, and `Image` **don't change**. If you find yourself editing them, stop: that's the Open/Closed Principle telling you something's off. Once Sobel works, so does `--preset sketch`.

---

## Testing

`./build/imgtool --test` runs everything in `Tests.cpp`: unit tests worked out by hand (for example, `Rotate(90)` of a 2 × 3 grid, and box-blurring `{0, 0, 9}` at the clamped edge), plus **golden-image tests** that compare whole filtered photos with `images/test/expected/*.png`, allowing a difference of 1 per channel. All provided tests must pass.

`Test.h` is itself a short example of **function templates**: one `check(what, actual, expected)` works for `int`, `Color`, `Matrix<int>`, and `std::string`, because the compiler writes a separate version for each combination you use.

```cpp
t.check("rows", m.rows(), 2);
t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);       // doubles
t.checkThrows<std::out_of_range>("at(9, 9)", [&] { m.at(9, 9); });    // exception type in < >
```

**Write at least 10 tests of your own** in `yours()`. Cover:

- `Matrix` with at least two element types besides `int` (`double`, `Color`, `std::string`, …), plus a negative size
- an identity that must hold, such as `Rotate(90)` four times or `FlipV` twice
- the sums of `emboss` and `sobelY` (`checkNear`), and one `convolve` result you worked out by hand
- your preset's `name()`, and one filter applied to a tiny hand-built `Grid` with a known result

---

## Sample Runs

```text
$ ./build/imgtool images/Hulda.png out.png -b 20 --preset sketch -r 90
INPUT   : images/Hulda.png
OUTPUT  : out.png
ORDER   : brighten(20) sketch rotate(90)

Loaded: Image(546 x 640)
Filters: brighten(20) -> sketch[grayscale -> sobel -> invert] -> rotate(90)
Result: Image(640 x 546)
Saved: out.png

$ ./build/imgtool --test
...
ALL PASS: 81 passed, 0 failed        (your count will differ)
```

---

## What to Submit

### 1. Code: pushed to your repo by 11:59 p.m. Thu May 6

`Matrix.h`, `Adjust.cpp`, `Geometry.cpp`, `Kernel.cpp`, `Pipeline.cpp`, `FilterFactory.cpp`, `Sobel.h`, `Sobel.cpp`, `Args.cpp`, and `Tests.cpp`, in your repo's `P03` folder. Don't commit `build/`.

### 2. Your README: printed and handed in at class Thu May 6, and pushed

Replace this file with **your own** README, following [`docs/README_TEMPLATE.md`](docs/README_TEMPLATE.md). It must include:

- **Build and run instructions** a classmate could follow on a fresh machine
- **Five example commands** with their output: at least two with kernels, one with your preset, and one that nests a preset between other filters
- **The output of `./build/imgtool --test`** (the summary line at minimum)
- **Discussion:** your answers to the questions in the template, in your own words
- **Known problems**, honestly stated

---

## Rubric

> _The program must build. If it doesn't, it's graded as a failure._

| Category                 | Points  | Details                                                                                               |
| ------------------------ | ------- | ----------------------------------------------------------------------------------------------------- |
| **Builds clean**         | 5       | No errors, no warnings                                                                                |
| **`Matrix<T>`**          | 15      | Every member; out-of-class template syntax; `forEach` member template; `operator<<` function template |
| **Pixel filters**        | 10      | All five ported; setup done once in `Contrast` and `Gamma` constructors; validation                   |
| **Geometry**             | 10      | `FlipH` and `Rotate`: all four angles, shape swaps, odd sizes, identities hold                        |
| **Kernels**              | 15      | Validation, `sum`, `convolve` with clamp-to-edge, all named kernels, `operator<<`                     |
| **Pipeline**             | 10      | Ownership by move; ignores null; order; `steps` and nested `name`                                     |
| **Sobel (from scratch)** | 10      | Own `.h`/`.cpp`; correct gradient magnitude; wired through `Args` and the factory **only**            |
| **Factory and presets**  | 10      | Every filter registered; `create` throws on unknown names; `preset()` captures by value; your preset  |
| **Your tests**           | 5       | At least 10, covering the list above                                                                  |
| **README**               | 10      | Printed in class and pushed; instructions, examples, test output, thoughtful discussion               |
| **Total**                | **100** |                                                                                                       |

### Extra Credit (up to +15)

| Option                                                                                                                                                                                                         | Points |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------ |
| `--scale P` (percent, 10–400) as a new `Filter` using **bilinear interpolation**: each new pixel is a weighted average of the 4 nearest old pixels. Explain the formula in your README and show a before/after | +10    |
| `--list` prints every name from `FilterFactory::names()`, one per line (needs an `Args` flag and a small `main` change: explain why that change is acceptable)                                                 | +5     |
| A 5 × 5 Gaussian kernel (`1 4 6 4 1` binomial weights, ÷ 256) registered as `gaussian5`, with a test proving `convolve` handles any odd size                                                                   | +5     |

### Deductions

| Issue                                                                                                   | Penalty       |
| ------------------------------------------------------------------------------------------------------- | ------------- |
| Raw `new` / `delete` anywhere                                                                           | −10           |
| Modified `main.cpp`, `Filter.h`, `PixelFilter.h`, `Pipeline.h`, or `Image.*` (outside the extra credit) | −10 per file  |
| An `if`/`else` chain of filter names anywhere but `Args`                                                | −10           |
| Clamping inside a convolution sum, or writing into the input while convolving                           | −5            |
| Off-by-one at an image edge (flip, rotate, or convolve)                                                 | −5 per filter |
| Does not build on the grader's machine                                                                  | up to −50     |
