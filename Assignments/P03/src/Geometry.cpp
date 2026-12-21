// Geometry.cpp — FlipV is the example. YOU write FlipH and Rotate.

#include "Geometry.h"

#include <stdexcept>
#include <utility>   // std::swap, std::move

// ---- FlipV: the complete example ----

std::string FlipV::name() const { return "flipV"; }

void FlipV::apply(Grid& pixels) {
    const int h = pixels.rows();
    // Swap row r with row h-1-r, only for the top half. Going past the
    // middle would swap every pair back again.
    for (int r = 0; r < h / 2; ++r)
        for (int c = 0; c < pixels.cols(); ++c)
            std::swap(pixels(r, c), pixels(h - 1 - r, c));
}

// ---- FlipH ----

std::string FlipH::name() const { return "flipH"; }

void FlipH::apply(Grid& pixels) {
    (void)pixels;   // TODO: swap column c with column w-1-c, left half only
}

// ---- Rotate ----

Rotate::Rotate(int degrees) : degrees_(degrees) {
    // TODO: throw std::invalid_argument unless degrees is 0, 90, 180, or 270
}

std::string Rotate::name() const { return labelWithValue("rotate", degrees_); }

void Rotate::apply(Grid& pixels) {
    // TODO: see the mapping table in README Part 3. Build a new Grid of the
    //       right shape, fill it, then  pixels = std::move(result);
    (void)pixels;
}
