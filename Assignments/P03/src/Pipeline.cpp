// Pipeline.cpp — YOU implement the functions marked TODO.

#include "Pipeline.h"

#include <utility>

Pipeline::Pipeline(std::string label) : label_(std::move(label)) {}

int Pipeline::size() const { return static_cast<int>(filters_.size()); }

void Pipeline::add(std::unique_ptr<Filter> f) {
    // TODO: ignore nullptr; otherwise MOVE f into filters_
    (void)f;
}

void Pipeline::apply(Grid& pixels) {
    // TODO: apply every filter, in order. Loop with  const auto&
    (void)pixels;
}

std::string Pipeline::steps() const {
    return "(none)";   // TODO: the filters' names joined with " -> "
}

std::string Pipeline::name() const {
    return label_;   // TODO: label_[steps]
}
