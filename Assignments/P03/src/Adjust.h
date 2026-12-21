#pragma once

#include "PixelFilter.h"

#include <array>
#include <string>

// -----------------------------------------------------------------------
// The six P01 adjustments, each now its own class.  (header provided)
//
// Each one overrides transform() (the formula) and name(). YOU move each
// formula from your P01 Image.cpp into Adjust.cpp. Brighten is done as
// the example.
//
// Notice that Contrast and Gamma do their expensive setup ONCE, in the
// constructor, and keep the result in a data member. transform() runs
// once per pixel (hundreds of thousands of times), so it stays cheap.
// -----------------------------------------------------------------------

class Grayscale : public PixelFilter {
public:
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
};

class Sepia : public PixelFilter {
public:
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
};

class Invert : public PixelFilter {
public:
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
};

class Brighten : public PixelFilter {
public:
    explicit Brighten(int amount);
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
private:
    int amount_;
};

class Contrast : public PixelFilter {
public:
    // amount in [-255, 255], or throws std::invalid_argument.
    // Computes the contrast factor F once.
    explicit Contrast(int amount);
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
private:
    int amount_;
    double factor_;
};

class Gamma : public PixelFilter {
public:
    // g > 0, or throws std::invalid_argument. Fills the lookup table once.
    explicit Gamma(double g);
    std::string name() const override;
protected:
    Color transform(const Color& c) const override;
private:
    double gamma_;
    std::array<int, 256> table_{};   // table_[v] = corrected value of channel v
};
