#pragma once

#include "Image.h"       // Grid
#include "Operation.h"   // labelWithValue, for name()

#include <string>

// -----------------------------------------------------------------------
// Filter — the abstract base class for every image operation.  (provided)
//
//   = 0 makes a function PURE VIRTUAL: Filter has no body for it, so you
//   can't create a plain Filter, only derived classes that implement both.
//
//   The VIRTUAL DESTRUCTOR matters: a Pipeline deletes its filters through
//   Filter pointers. Without 'virtual', deleting a Rotate through a
//   Filter* would run only ~Filter(), which is undefined behavior.
//
// Every filter is one interchangeable algorithm behind the same
// interface. That is the STRATEGY pattern.
// -----------------------------------------------------------------------
class Filter {
public:
    virtual ~Filter() = default;

    // Change the grid in place. A filter may change the grid's shape.
    virtual void apply(Grid& pixels) = 0;

    // "grayscale", "brighten(20)", "sketch[grayscale -> sobel -> invert]"
    virtual std::string name() const = 0;
};
