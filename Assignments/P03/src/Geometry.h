#pragma once

#include "Filter.h"

#include <string>

// -----------------------------------------------------------------------
// Geometry filters: they MOVE pixels instead of changing their colors.
// (header provided)
//
// They derive from Filter directly, not PixelFilter: a flip needs to see
// two pixels at once, and a rotation builds a grid of a different shape.
// -----------------------------------------------------------------------

class FlipH : public Filter {   // mirror left <-> right
public:
    void apply(Grid& pixels) override;
    std::string name() const override;
};

class FlipV : public Filter {   // mirror top <-> bottom  (provided example)
public:
    void apply(Grid& pixels) override;
    std::string name() const override;
};

class Rotate : public Filter {  // clockwise
public:
    // degrees must be 0, 90, 180, or 270, or throws std::invalid_argument.
    // (Args already checks, but a class should protect its own rules.)
    explicit Rotate(int degrees);
    void apply(Grid& pixels) override;
    std::string name() const override;
private:
    int degrees_;
};
