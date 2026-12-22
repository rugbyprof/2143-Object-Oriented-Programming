<details>
<summary>⚙️ Metadata (auto-managed by <code>readmees</code> — edit values, not structure)</summary>

```yaml
is_due: true
id: P01
name: P01
title: Image Tool, Part 1 — Colors, Images, and Real Formulas
description: Color class with operator overloading, an RAII Image class (static factory,
  exceptions), a command-line parser, and six published image-adjustment formulas
category: Assignments
date_due:
  month: 3
  day: 30
  year: 2027
  hour: 2359
```

</details>


# P01 — Image Tool, Part 1: Colors, Images, and Real Formulas

**Assigned:** Thu Mar 4 · **Due:** Tue Mar 30, 2027
**Submit:** a printed copy of your README in class on Tue Mar 30, **and** your code and README pushed to your repo by **11:59 p.m.** that day.

## Overview

You'll build `imgtool`, a command-line photo editor:

```bash
./build/imgtool images/Hulda.png out.png --contrast 40 --sepia --open
```

The formulas inside it aren't classroom inventions. Photo editors, TV broadcast standards, and graphics cards use the same ones: the **BT.601 luma** weights for grayscale, a **sepia-tone matrix**, a **contrast factor**, and **gamma correction**. They're short, but they're real, and getting them exactly right is real-world programming.

|           Original            |         `-g` grayscale         |         `-s` sepia         |         `-i` invert         |       `-c 80` contrast        |       `-y 2.2` gamma       |
| :---------------------------: | :----------------------------: | :------------------------: | :-------------------------: | :---------------------------: | :------------------------: |
| ![](docs/images/original.jpg) | ![](docs/images/grayscale.jpg) | ![](docs/images/sepia.jpg) | ![](docs/images/invert.jpg) | ![](docs/images/contrast.jpg) | ![](docs/images/gamma.jpg) |

This is the first of two programs that build the same tool:

| Program            | You build                                                               | The tool can…                                                                       |
| ------------------ | ----------------------------------------------------------------------- | ----------------------------------------------------------------------------------- |
| **P01** (this one) | `Color`, `Image`, `Args`, six adjustments                               | load, adjust (grayscale, sepia, invert, brighten, contrast, gamma), save            |
| P03                | filter classes, a `Matrix<T>` template, convolution kernels, a pipeline | everything above, plus flip, rotate, blur, sharpen, emboss, edge detection, presets |

**OOP ideas in this program:** encapsulation and class invariants, operator overloading (member and `friend`), static factory methods, a private constructor, RAII with `std::unique_ptr` and a custom deleter, exceptions, the Rule of Zero, `const`-correctness, and separate compilation.

---

## Project Structure

```
P01/
├── README.md               ← these instructions (replace with YOUR README; see "What to Submit")
├── CMakeLists.txt          ← provided (compiles every src/*.cpp)
├── src/
│   ├── main.cpp            ← provided, do not modify
│   ├── Color.h             ← provided
│   ├── Color.cpp           ← YOU (Part 1)
│   ├── Image.h             ← provided
│   ├── Image.cpp           ← YOU (Parts 2 and 3)
│   ├── Operation.h         ← provided: one operation {name, value}
│   ├── Args.h              ← provided
│   ├── Args.cpp            ← YOU (Part 4)
│   ├── Tests.cpp           ← provided tests + YOUR tests
│   ├── Test.h, Tests.h     ← provided: a tiny test harness
│   ├── Console.h           ← provided: colored output (printError, printStatus, ...)
│   ├── Platform.h / .cpp   ← provided: openInDefaultViewer (for --open)
│   └── stb_impl.cpp        ← provided, do not modify (see "The One Definition Rule")
├── include/                ← stb_image.h, stb_image_write.h (third-party, public domain)
├── images/                 ← photos to try: Hulda.png/.jpg, my_82_jeep.png, ...
│   └── test/               ← hulda_small.png and expected/ results for the tests
└── docs/
    ├── README_TEMPLATE.md  ← the outline for YOUR README
    └── images/             ← the pictures in this file
```

---

## Build, Run, Test

Run these from the `P01/` folder:

```bash
cmake -S . -B build          # configure, once (Windows MSYS2: add -G Ninja)
cmake --build build          # build, every time you change code
./build/imgtool --test       # run the unit tests
./build/imgtool images/Hulda.png out.png --sepia
```

On Windows, run `.\build\imgtool.exe`. There are no libraries to download, so this builds offline.

**The starter builds and runs.** `--test` runs, and most tests fail: **the failing tests are your checklist.** Work through them in the order of the parts below. You don't need `Args` (Part 4) to run the tests, so you can finish `Color` and `Image` first.

> Run `--test` from the `P01/` folder. Some tests load `images/test/...` by a relative path.

### Suggested schedule

| By          | Have done                                                       |
| ----------- | --------------------------------------------------------------- |
| Tue Mar 9   | Part 1: every `Color` test passes                               |
| Thu Mar 11  | Part 2: `Image` basics, load, and save tests pass               |
| *Mar 15–19* | *Spring Break*                                                  |
| Tue Mar 23  | Part 3: every adjustment test passes, golden images included    |
| Thu Mar 25  | *Exam 2. Don't leave P01 for this week.*                        |
| Tue Mar 30  | Part 4 (`Args`), your own tests, your README printed and pushed |

---

## Part 1 — `Color` (implement `Color.cpp`)

`Color.h` is provided. Its constructor clamps every channel to [0, 255], and the channels are **private**, so **no `Color` can ever be out of range**. That rule is the class's **invariant**. If you build every result with the `Color(int, int, int)` constructor, your operators keep the invariant for free.

| Function               | Behavior                                                                                                                                  |
| ---------------------- | ----------------------------------------------------------------------------------------------------------------------------------------- |
| `gray(level)`          | `Color(level, level, level)`                                                                                                              |
| `fromHex("#ff8000")`   | `Color(255, 128, 0)`. The `#` is optional. Exactly 6 hex digits, or throw `std::invalid_argument`. `std::stoi("ff", nullptr, 16)` is 255. |
| `operator[](ch)`       | 0 → r, 1 → g, 2 → b; anything else throws `std::out_of_range`. Returns `int`, not `int&`. (Why? See your README questions.)               |
| `luminance()`          | `0.299 r + 0.587 g + 0.114 b`, **rounded** with `std::lround` (Part 3 explains the formula)                                               |
| `+`, `-` (Color)       | channel by channel, clamped                                                                                                               |
| `+ int`                | add to all three channels, clamped                                                                                                        |
| `* double`, `double *` | scale all three, rounded, clamped. The `double * Color` version is a `friend`: write it in **one line** using the member `operator*`.     |
| `==`, `!=`             | all three channels equal                                                                                                                  |
| `<<`                   | prints `rgb(255, 128, 0)`                                                                                                                 |

Clamping right away has a cost: `-b 100 -b -100` does **not** give back the original image, because the first step already clipped the bright pixels at 255. That's the price of the invariant. In exchange, no other code ever has to check for out-of-range channels. You'll explain this trade-off in your README.

---

## Part 2 — `Image` (implement `Image.cpp`, except the adjustments)

### Storage and the invariant

An `Image` stores its pixels in **one** `std::vector<Color>`, row by row. Pixel `(row, col)` lives at `pixels_[row * width_ + col]`:

```
         col 0   col 1   col 2
row 0    [0]     [1]     [2]
row 1    [3]     [4]     [5]        width_ = 3, height_ = 2
```

**Invariant:** `width_ ≥ 1`, `height_ ≥ 1`, and `pixels_.size() == width_ * height_`. The members are private, and every member function keeps that true.

| Function                  | What it does                                                                                                         |
| ------------------------- | -------------------------------------------------------------------------------------------------------------------- |
| `Image(w, h, fill)`       | Throw `std::invalid_argument` if either dimension is < 1. (The member initializers and the fill are provided.)       |
| `index(row, col)`         | Throw `std::out_of_range` if `(row, col)` is outside the image. Say which row/col and the image size in the message. |
| `at(row, col)`            | provided: uses `index`                                                                                               |
| `operator<<`              | prints `Image(546 x 640)` (width x height)                                                                           |
| `load(filename)`          | see below                                                                                                            |
| `save(filename, quality)` | see below                                                                                                            |

### The Rule of Zero

`Image` has no destructor, copy constructor, or assignment operator, and it shouldn't. Its only resource is a `std::vector`, which already copies, moves, and frees itself correctly, so the versions the compiler writes are right. Copying an `Image` makes a completely independent image. One provided test checks exactly that.

### `Image::load` and RAII

`load` is a **static factory method**: the only way to get an `Image` from a file. It calls `stbi_load`, a C function that `malloc`s a buffer of bytes `r, g, b, r, g, b, …`. That buffer **must** be released with `stbi_image_free` on every path, *including when you throw*. Don't free it by hand. Let an object do it:

```cpp
int w = 0, h = 0, channelsInFile = 0;

std::unique_ptr<unsigned char, decltype(&stbi_image_free)> data(
    stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3),   // 3 = force RGB
    &stbi_image_free);                                         // the "deleter"

if (!data)
    throw std::runtime_error("cannot read image '" + filename + "'");

// make an Image(w, h), then copy each 3 bytes into a Color
// When 'data' goes out of scope, stbi_image_free runs automatically.
```

That's **RAII** (Resource Acquisition Is Initialization): tie a resource to an object's lifetime, and its destructor cleans up. A `unique_ptr` normally calls `delete`, but you can give it any cleanup function. Here it's `stbi_image_free`.

Pixel number `i` (counting row by row) starts at byte `3 * i`.

### `Image::save`

1. Flatten the pixels into a `std::vector<unsigned char>` of `r, g, b, r, g, b, …` (no clamping needed: a `Color` can't be out of range).
2. Pick the writer by the **lowercase** extension (`lowerExtension` is provided):
   - `.jpg` / `.jpeg` → `stbi_write_jpg(name, w, h, 3, data, quality)`
   - `.bmp` → `stbi_write_bmp(name, w, h, 3, data)`
   - anything else → `stbi_write_png(name, w, h, 3, data, w * 3)`
3. Each one returns 0 on failure. Throw `std::runtime_error` if it did.

### Why throw instead of print?

`Image` doesn't know whether it's running in a terminal, a unit test, or a GUI, so it just *reports* the problem by throwing. `main.cpp` catches the exception and decides what to do: print it and exit with status 1. Keeping "detect the problem" separate from "tell the user" is what lets `Image` be reused unchanged in P03 and in the tests.

### The One Definition Rule (`stb_impl.cpp`)

stb is a "single-header" library: each `.h` holds the function **bodies** too, and they're compiled only when `STB_IMAGE_IMPLEMENTATION` is defined first. A function may be defined only **once** in a whole program, so those `#define`s live in exactly one file, `stb_impl.cpp`. Your `Image.cpp` includes the headers **without** them. If you see `duplicate symbol stbi_load`, some other file defined the macros too.

---

## Part 3 — Adjustments: Real Formulas

Each adjustment changes every pixel with a published formula. Implement them in `Image.cpp`.

**The rounding rule (all of them):** do the math in `double`, round with `roundToInt` (provided; it uses `std::lround`), and pass the results to the `Color` constructor, which clamps. Truncating instead of rounding is off by one often enough that the unit tests catch it.

### Grayscale: ITU-R BT.601 luma

```
Y = 0.299 R + 0.587 G + 0.114 B          each pixel becomes  Color::gray(Y)
```

Why not just `(R + G + B) / 3`? Your eyes are far more sensitive to green light than to blue, so a pure-green pixel *looks* much brighter than a pure-blue one at the same value. These weights come from **ITU-R Recommendation BT.601**, the international standard for digital television. TV broadcasts, JPEG files, and most photo software use them to measure brightness. Your `Color::luminance()` already computes Y, so `grayscale()` is a three-line loop.

### Sepia: the sepia-tone matrix

Old photographs turned brown because of the chemicals used to tone them. This widely published matrix imitates that look. Each new channel is a weighted mix of all three old ones:

```
R' = 0.393 R + 0.769 G + 0.189 B
G' = 0.349 R + 0.686 G + 0.168 B
B' = 0.272 R + 0.534 G + 0.131 B
```

Round each result, then let `Color` clamp. The first two rows add up to more than 1, so bright pixels overshoot 255 and clamp: white becomes `rgb(255, 255, 239)`, a warm cream. That's what the matrix is designed to do.

### Invert: the photographic negative

```
c' = 255 − c          for each channel
```

One line with `Color`'s `operator-`. Inverting twice gives back the original exactly.

### Brighten

```
c' = c + amount       for each channel, amount in [-255, 255]
```

One line with `Color`'s `operator+(int)`.

### Contrast: the contrast-correction factor

Contrast stretches every channel away from (or squeezes it toward) the middle gray value, 128. For an amount `C` in [-255, 255], this widely used formula computes a factor `F` once:

```
F  = 259 (C + 255) / (255 (259 − C))
c' = F (c − 128) + 128
```

- `C = 0` gives `F = 1`: no change.
- `C > 0` gives `F > 1`: darks get darker and lights get lighter.
- `C < 0` gives `F < 1`, and `C = −255` gives `F = 0`: everything becomes flat gray.

The constants 259 and 255 make `F` grow smoothly from 0 to large values while never dividing by zero for `C` in range. Compute `F` once, before the loop, in `double`.

### Gamma correction: the power law

```
c' = 255 · (c / 255)^(1 / γ)          γ > 0;  throw std::invalid_argument otherwise
```

Screens don't show brightness in a straight line: a pixel value of 128 doesn't look half as bright as 255. Gamma correction fixes that with a power curve. Every monitor, camera, and graphics card applies one (sRGB, the standard for the web, is built around γ ≈ 2.2).

- `γ = 1`: no change.
- `γ > 1`: brightens the shadows and midtones.
- `γ < 1`: darkens them.
- Black (0) and white (255) never move.

Use `std::pow`.

> **Real-world trick (optional, same results):** there are only 256 possible channel values, so a real photo editor computes the answer for each of them **once** into a lookup table (`std::array<int, 256>`), then just looks each channel up. That's 256 calls to `pow` instead of three per pixel. P03 asks you to do it this way.

---

## Part 4 — `Args` (implement `Args.cpp`)

### Usage

```bash
./build/imgtool <input_image> <output_image> [options]
./build/imgtool --test
```

Both file names are required and must end in `.png`, `.jpg`, `.jpeg`, or `.bmp`, in any capitalization (`isImageFile` is provided).

| Option         | Short  | Value                  | Becomes                 |
| -------------- | ------ | ---------------------- | ----------------------- |
| `--grayscale`  | `-g`   |                        | `{"grayscale", 0}`      |
| `--sepia`      | `-s`   |                        | `{"sepia", 0}`          |
| `--invert`     | `-i`   |                        | `{"invert", 0}`         |
| `--brighten N` | `-b N` | integer in [-255, 255] | `{"brighten", N}`       |
| `--contrast N` | `-c N` | integer in [-255, 255] | `{"contrast", N}`       |
| `--gamma X`    | `-y X` | number in [0.1, 10]    | `{"gamma", X}`          |
| `--open`       |        |                        | sets `args.open = true` |

> Gamma is `-y` because γ looks like a y, and `-g` was taken.

Valued options accept all four forms: `--brighten 20`, `--brighten=20`, `-b 20`, and `-b=20`. **Negative values are legal**: `--brighten -20` must work even though `-20` starts with a dash. (`looksLikeOption` already knows that `-20` is a number.)

### `Operation` and `args.order`

Every image option is stored as an `Operation` (see `Operation.h`), **in the order typed**:

```bash
./build/imgtool a.png b.png -b 40 -g -b -10
# args.order = { {"brighten", 40}, {"grayscale", 0}, {"brighten", -10} }
```

Why not `bool grayscale` and `int brighten` members? Options can repeat with different values, and **order matters**: brightening *then* going gray gives a different image from going gray *then* brightening. One `int brighten` member could only remember the last value. A list of operations remembers everything, in order.

### Errors

On any error, call `fail(message)` (provided). It prints a red `Error:` line and the usage, then exits with status 1. Your messages don't have to match these word for word, but each must say **what** went wrong and **which** argument caused it:

| Situation                                 | Example message                                                     |
| ----------------------------------------- | ------------------------------------------------------------------- |
| no arguments                              | `input and output files are required`                               |
| only one argument                         | `output file is required`                                           |
| not an image name                         | `output must be an image file (.png, .jpg, .jpeg, .bmp): 'out.txt'` |
| unknown option                            | `unknown option '--sepai'`                                          |
| value missing                             | `'--brighten' requires a value`                                     |
| next token is an option, not a value      | `'--brighten' expected a value but got option '--sepia'`            |
| not an integer (`twenty`, `20abc`, `2.5`) | `invalid integer for '--brighten': 'twenty'`                        |
| not a number (`2.2x`)                     | `invalid number for '--gamma': '2.2x'`                              |
| out of range                              | `'--contrast' must be in [-255, 255]`                               |

**`toInt` and `toDouble`:** use `std::stoi(text, &used)` / `std::stod(text, &used)`. They throw on `"twenty"`, but **not** on `"20abc"`: `stoi` reads 20 and stops. So also check that `used == text.size()`. Catch the exception and call `fail`. No CLI libraries (`getopt`, `cxxopts`, Boost): the point is to write it.

### Why is the constructor private?

`Args()` is private, so the only way to get an `Args` is `Args::parse()`, which validates everything first. That means **every `Args` object in the program is valid**, and no other code ever has to re-check it. A constructor can't do this as cleanly, because a constructor can't decline to make an object.

### `Args::print`

```
INPUT   : images/Hulda.png
OUTPUT  : out.png
ORDER   : brighten(20) sepia gamma(2.2)
```

`Operation::label()` gives you `sepia` or `brighten(20)`. With no operations, `ORDER   :` has nothing after the colon.

---

## Testing

`./build/imgtool --test` runs every test in `Tests.cpp`. Two kinds are provided:

- **Unit tests** check one function with a value worked out by hand. Example: sepia of `rgb(50, 100, 150)` must be `rgb(125, 111, 87)`. Do that one on paper: it's a good way to understand the matrix.
- **Golden-image tests** apply an adjustment to the whole photo `images/test/hulda_small.png` and compare the result, pixel by pixel, with `images/test/expected/*.png`, made by the instructor's solution. Every channel must be within 1. A failure names the first pixel that's furthest off, which tells you where to look. This is how real image libraries are tested.

**Write at least 8 tests of your own** in `yours()`. Cover:

- clamping at **both** ends (below 0 and above 255) for at least two `Color` operators
- a bad `fromHex` that isn't the provided one, and `operator[]` with a negative index
- an `Image` whose constructor should throw, and an `at()` that should throw
- one property of an adjustment that must always hold. For example: inverting twice gives the original; `contrast(-255)` makes everything `rgb(128, 128, 128)`; gamma never moves black or white.

---

## Sample Run

```text
$ ./build/imgtool images/Hulda.png out.png -b 20 --sepia --gamma=1.5 --open
INPUT   : images/Hulda.png
OUTPUT  : out.png
ORDER   : brighten(20) sepia gamma(1.5)

Loaded: Image(546 x 640)
Applied: brighten(20)
Applied: sepia
Applied: gamma(1.5)
Saved: out.png
```

Errors to try: `images/nope.png out.png` (load throws), `images/Hulda.png /no/such/folder/out.png -g` (save throws), plus every row of the error table.

`--open` shows the result in your default image viewer. In Codespaces or over SSH there's no display, so `main` prints a warning, and that's fine.

---

## What to Submit

### 1. Code: pushed to your repo by 11:59 p.m. Tue Mar 30

`src/Color.cpp`, `src/Image.cpp`, `src/Args.cpp`, and `src/Tests.cpp` (with your tests), in your repo's `P01` folder. Don't commit `build/`.

### 2. Your README: printed and handed in at class Tue Mar 30, and pushed

Replace this file (`P01/README.md` in your repo) with **your own** README, following [`docs/README_TEMPLATE.md`](docs/README_TEMPLATE.md). These instructions stay in the course repo. Your README must include:

- **Build and run instructions** that a classmate could follow on a fresh machine
- **Five example commands** with their output: at least two that use the same operations in a different order (explain why the results differ), and at least two that produce errors
- **The output of `./build/imgtool --test`** (the summary line at minimum)
- **Discussion:** your answers to the questions in the template, in your own words
- **Known problems:** anything that doesn't work, honestly stated

Print it from GitHub's rendered view (or any Markdown preview), not as raw text.

---

## Rubric

> [!IMPORTANT]
> _The program must build. If it doesn't, it's graded as a failure._
> 
> Your code should be uploaded to your course repo placed in a **Programs** folder. Example: **`your_repository/Programs/P01`**

| Category               | Points  | Details                                                                                    |
| ---------------------- | ------- | ------------------------------------------------------------------------------------------ |
| **Builds clean**       | 5       | No errors, no warnings                                                                     |
| **Color**              | 20      | Every operator and factory; invariant never broken; throws where specified                 |
| **Image basics**       | 10      | Constructor validation, bounds-checked `index`/`at`, `operator<<`, copies are independent  |
| **Image::load (RAII)** | 10      | `unique_ptr` with `stbi_image_free`; throws on failure; pixels correct                     |
| **Image::save**        | 5       | PNG/JPG/BMP by extension; throws on failure                                                |
| **Adjustments**        | 15      | All six formulas; every unit and golden-image test passes                                  |
| **Args**               | 15      | All options and forms, negative values, repeats; every error case; `print` format          |
| **Your tests**         | 5       | At least 8, covering the list above                                                        |
| **README**             | 10      | Printed in class and pushed; instructions, examples, test output, thoughtful discussion    |
| **Code quality**       | 5       | Helpers in the unnamed namespace, `const` where it belongs, no dead code, consistent style |
| **Total**              | **100** |                                                                                            |

### Deductions

| Issue                                                     | Penalty   |
| --------------------------------------------------------- | --------- |
| `Image` prints errors or calls `exit` instead of throwing | −10       |
| Manual `stbi_image_free` instead of RAII                  | −10       |
| Truncating instead of rounding in an adjustment           | −5        |
| `argv[3]`-style indexing without a bounds check           | −10       |
| CLI library used                                          | −20       |
| Does not build on the grader's machine                    | up to −50 |
