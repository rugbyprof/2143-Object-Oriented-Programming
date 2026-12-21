#pragma once

#include "Filter.h"

// -----------------------------------------------------------------------
// PixelFilter — a Filter that changes each pixel on its own, without
// looking at any neighbors.  (provided)
//
// Every P01 adjustment had the same loop:
//     for (Color& c : pixels_)  c = <formula>(c);
// Only the formula changed. So the loop is written ONCE, here, and each
// derived class supplies just the formula by overriding transform().
//
//     Filter            apply(), name()          (abstract)
//       └─ PixelFilter  apply() is written here; transform() is abstract
//            ├─ Grayscale    transform(): Color::gray(c.luminance())
//            ├─ Sepia        transform(): the sepia matrix
//            └─ ...
//
// A base class that fixes the steps of an algorithm and lets derived
// classes fill in one step is the TEMPLATE METHOD pattern. ("Template"
// here is the design-pattern word. It has nothing to do with C++
// templates.)
//
// 'final' means no class further down may override apply() again.
// 'protected' means only PixelFilter and its derived classes can call
// transform().
// -----------------------------------------------------------------------
class PixelFilter : public Filter {
public:
    void apply(Grid& pixels) final {
        pixels.forEach([this](Color& c) { c = transform(c); });
    }

protected:
    // The formula: one pixel in, one pixel out.
    virtual Color transform(const Color& c) const = 0;
};
