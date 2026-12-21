#pragma once

#include "Filter.h"

#include <memory>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Pipeline — runs a list of filters in order.  (header provided)
//
// A Pipeline OWNS its filters:  vector<unique_ptr<Filter>>
//   * pointers, because the filters are DIFFERENT types. A
//     vector<Filter> can't hold them (Filter is abstract, and a Rotate
//     copied into a Filter-sized slot would be SLICED).
//   * unique_ptr, so each filter is deleted automatically, exactly once.
//     A unique_ptr can't be copied, so neither can a Pipeline, and the
//     "two copies delete the same filters" bug can't even compile.
//
// A Pipeline IS A Filter too. So a Pipeline can be added to another
// Pipeline, and code that runs filters can't tell one filter from a
// whole group of them. That's the COMPOSITE pattern. Presets such as
// "sketch" are pipelines inside the main pipeline.
// -----------------------------------------------------------------------
class Pipeline : public Filter {
public:
    explicit Pipeline(std::string label = "pipeline");

    // Takes ownership of f. Ignores nullptr.
    void add(std::unique_ptr<Filter> f);

    // Applies every filter, in the order they were added.
    void apply(Grid& pixels) override;

    // "rotate(90) -> grayscale", or "(none)" if there are no filters.
    std::string steps() const;

    // label[steps]:  "sketch[grayscale -> sobel -> invert]"
    std::string name() const override;

    int size() const;   // number of filters (a nested pipeline counts as 1)

private:
    std::string label_;
    std::vector<std::unique_ptr<Filter>> filters_;
};
