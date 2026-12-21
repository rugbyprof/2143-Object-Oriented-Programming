// Kernel.cpp — YOU implement the functions marked TODO.

#include "Kernel.h"

#include <algorithm>   // std::clamp
#include <stdexcept>
#include <utility>     // std::move

Kernel::Kernel(Matrix<double> weights) : weights_(std::move(weights)) {
    // TODO: throw std::invalid_argument unless weights_ is square, with an
    //       odd size of at least 3
}

int Kernel::size() const { return weights_.rows(); }

double Kernel::operator()(int r, int c) const { return weights_.at(r, c); }

double Kernel::sum() const {
    return 0.0;   // TODO: a range-for over weights_ works (Matrix has begin/end)
}

Matrix<double> Kernel::convolve(const Matrix<double>& input) const {
    // TODO: README Part 4 has the formula and the edge rule.
    return input;
}

std::ostream& operator<<(std::ostream& os, const Kernel& k) {
    (void)k;
    return os;   // TODO: one line, reusing Matrix's operator<<
}

// ---- Named kernels ----

Kernel Kernel::identity() {
    return Kernel(Matrix<double>(3, 3, {0, 0, 0,
                                        0, 1, 0,
                                        0, 0, 0}));
}

// TODO: the other six. The weights are in README Part 4.
Kernel Kernel::boxBlur() { return identity(); }
Kernel Kernel::gaussianBlur() { return identity(); }
Kernel Kernel::sharpen() { return identity(); }
Kernel Kernel::emboss() { return identity(); }
Kernel Kernel::sobelX() { return identity(); }
Kernel Kernel::sobelY() { return identity(); }
