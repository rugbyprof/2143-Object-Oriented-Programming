#pragma once

#include <sstream>
#include <string>

// "gamma" and 2.2 -> "gamma(2.2)";  "brighten" and 20 -> "brighten(20)"
inline std::string labelWithValue(const std::string& name, double value) {
    std::ostringstream out;
    out << name << "(" << value << ")";
    return out.str();
}

// -----------------------------------------------------------------------
// Operation — one image operation from the command line.  (provided)
//
//   --grayscale      ->  Operation{"grayscale", 0}
//   --rotate 90      ->  Operation{"rotate", 90}
//   --gamma=2.2      ->  Operation{"gamma", 2.2}
//   --preset sketch  ->  Operation{"sketch", 0}
//
// FilterFactory turns each Operation into a Filter object.
// -----------------------------------------------------------------------
struct Operation {
    std::string name;
    double value = 0;   // used by brighten, contrast, gamma, and rotate

    bool hasValue() const {
        return name == "brighten" || name == "contrast" || name == "gamma" || name == "rotate";
    }

    std::string label() const {
        return hasValue() ? labelWithValue(name, value) : name;
    }
};
