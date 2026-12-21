#pragma once

#include "Filter.h"
#include "Kernel.h"

#include <string>

// -----------------------------------------------------------------------
// KernelFilter — makes any Kernel usable as a Filter.  (provided: study it)
//
// A Kernel is just numbers. It knows nothing about Colors, Filters, or
// pipelines, and it shouldn't. KernelFilter wraps a Kernel and gives it
// the Filter interface, so every kernel plugs into the pipeline without
// changing Kernel or Pipeline:
//
//   pipeline.add(std::make_unique<KernelFilter>(Kernel::sharpen(), "sharpen"));
//
// A class that converts one interface into another is the ADAPTER pattern.
// -----------------------------------------------------------------------
class KernelFilter : public Filter {
public:
    KernelFilter(Kernel kernel, std::string name);

    // Splits the image into red, green, and blue Matrix<double>s,
    // convolves each one, and puts the Colors back together.
    void apply(Grid& pixels) override;
    std::string name() const override;

private:
    Kernel kernel_;
    std::string name_;
};
