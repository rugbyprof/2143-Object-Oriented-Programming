// Adjust.cpp — YOU port the P01 formulas. Brighten is the example.

#include "Adjust.h"

#include <cmath>
#include <stdexcept>

namespace {

// Rounds a double to the nearest int (2.5 -> 3, -2.5 -> -3).
[[maybe_unused]] int roundToInt(double x) {
    return static_cast<int>(std::lround(x));
}

}  // namespace

// ---- Brighten: the complete example ----

Brighten::Brighten(int amount) : amount_(amount) {}

std::string Brighten::name() const { return labelWithValue("brighten", amount_); }

Color Brighten::transform(const Color& c) const {
    return c + amount_;
}

// ---- Grayscale ----

std::string Grayscale::name() const { return "grayscale"; }

Color Grayscale::transform(const Color& c) const {
    return c;   // TODO: ITU-R BT.601 luma (Color already has it)
}

// ---- Sepia ----

std::string Sepia::name() const { return "sepia"; }

Color Sepia::transform(const Color& c) const {
    return c;   // TODO: the sepia matrix from P01
}

// ---- Invert ----

std::string Invert::name() const { return "invert"; }

Color Invert::transform(const Color& c) const {
    return c;   // TODO: 255 - each channel
}

// ---- Contrast ----

Contrast::Contrast(int amount) : amount_(amount), factor_(1.0) {
    // TODO: throw std::invalid_argument unless amount is in [-255, 255];
    //       then factor_ = 259(C + 255) / (255(259 - C))
}

std::string Contrast::name() const { return labelWithValue("contrast", amount_); }

Color Contrast::transform(const Color& c) const {
    (void)factor_;
    return c;   // TODO: c' = F(c - 128) + 128, rounded, for each channel
}

// ---- Gamma ----

Gamma::Gamma(double g) : gamma_(g) {
    // TODO: throw std::invalid_argument if g <= 0; then fill table_:
    //       table_[v] = round(255 * (v / 255)^(1 / g))   for v = 0 .. 255
}

std::string Gamma::name() const { return labelWithValue("gamma", gamma_); }

Color Gamma::transform(const Color& c) const {
    (void)table_;
    return c;   // TODO: look each channel up in table_
}
