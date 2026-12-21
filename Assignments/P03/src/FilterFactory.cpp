// FilterFactory.cpp — YOU finish the registry, preset(), and create().

#include "FilterFactory.h"

#include "Adjust.h"
#include "Geometry.h"
#include "Kernel.h"
#include "KernelFilter.h"
#include "Pipeline.h"
// TODO (README Part 7): #include "Sobel.h" once you've written it

#include <stdexcept>
#include <utility>

namespace {

// Returns a Creator that builds a Pipeline named 'label' holding one
// filter for each step. The lambda must capture label and steps BY VALUE:
// it runs long after preset() has returned and its parameters are gone.
[[maybe_unused]] FilterFactory::Creator preset(std::string label, std::vector<Operation> steps) {
    // TODO (README Part 6)
    return [label, steps](const Operation&) -> std::unique_ptr<Filter> {
        throw std::logic_error("preset() is not written yet (" + label + ")");
    };
}

}  // namespace

const std::map<std::string, FilterFactory::Creator>& FilterFactory::registry() {
    // 'static' inside a function: the table is built once, the first time
    // registry() runs, and lives until the program ends.
    static const std::map<std::string, Creator> table = {
        // ---- examples ----
        {"brighten", [](const Operation& op) {
             return std::make_unique<Brighten>(static_cast<int>(op.value)); }},
        {"blur", [](const Operation&) {
             return std::make_unique<KernelFilter>(Kernel::boxBlur(), "blur"); }},

        // TODO: grayscale, sepia, invert, contrast, gamma,
        //       flipH, flipV, rotate, gaussian, sharpen, emboss   (and sobel, Part 7)

        // ---- presets: whole pipelines with a name ----
        {"sketch",  preset("sketch",  {{"grayscale", 0}, {"sobel", 0}, {"invert", 0}})},
        {"vintage", preset("vintage", {{"sepia", 0}, {"contrast", -30}, {"gamma", 1.3}})},
        // TODO (README Part 6): your own preset, at least 3 steps
    };
    return table;
}

std::unique_ptr<Filter> FilterFactory::create(const Operation& op) {
    // TODO: find op.name in registry(). Not there: throw
    //       std::invalid_argument("no filter named '...'"). Otherwise call
    //       the Creator:  return it->second(op);
    throw std::logic_error("FilterFactory::create is not written yet ('" + op.name + "')");
}

std::vector<std::string> FilterFactory::names() {
    std::vector<std::string> result;
    for (const auto& [name, creator] : registry())
        result.push_back(name);
    return result;
}
