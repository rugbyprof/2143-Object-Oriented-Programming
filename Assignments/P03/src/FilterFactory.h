#pragma once

#include "Filter.h"
#include "Operation.h"

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// FilterFactory — turns an Operation into a Filter object.  (header provided)
//
//   auto f = FilterFactory::create({"rotate", 90});   // a Rotate(90)
//
// main.cpp builds the whole pipeline without naming one filter class:
//
//   for (const Operation& op : args.order)
//       pipeline.add(FilterFactory::create(op));
//
// Inside, a REGISTRY maps each name to a Creator: a small function that
// builds that filter. That's the FACTORY pattern. Adding a filter means
// adding one line to the registry. main.cpp never changes.
// -----------------------------------------------------------------------
class FilterFactory {
public:
    using Creator = std::function<std::unique_ptr<Filter>(const Operation&)>;

    // Throws std::invalid_argument("no filter named '...'") for an unknown name.
    static std::unique_ptr<Filter> create(const Operation& op);

    // Every registered name, in alphabetical order.
    static std::vector<std::string> names();

private:
    static const std::map<std::string, Creator>& registry();
};
