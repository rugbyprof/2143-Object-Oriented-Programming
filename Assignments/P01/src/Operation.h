#pragma once

#include <sstream>
#include <string>

// -----------------------------------------------------------------------
// Operation — one image operation from the command line.  (provided)
//
//   --grayscale      ->  Operation{"grayscale", 0}
//   --brighten 20    ->  Operation{"brighten", 20}
//   --gamma=2.2      ->  Operation{"gamma", 2.2}
//
// Why store the value WITH the name? So the same option can appear more
// than once with different values, and order is kept:
//
//   ./imgtool a.png b.png --brighten 40 --grayscale --brighten -10
//
// A single 'int brighten' member could only remember the last value
// (-10). A list of Operations remembers every one, in order.
// -----------------------------------------------------------------------
struct Operation {
    std::string name;
    double value = 0;   // used by brighten, contrast, and gamma

    bool hasValue() const {
        return name == "brighten" || name == "contrast" || name == "gamma";
    }

    // "grayscale", or "brighten(20)" / "gamma(2.2)" for valued operations.
    std::string label() const {
        if (!hasValue())
            return name;
        std::ostringstream out;
        out << name << "(" << value << ")";   // 20 prints as 20, 2.2 as 2.2
        return out.str();
    }
};
