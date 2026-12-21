#pragma once

#include "Matrix.h"

#include <ostream>

// -----------------------------------------------------------------------
// Kernel — a square grid of weights for CONVOLUTION.
// (header provided; YOU implement the TODOs in Kernel.cpp)
//
// Convolution replaces every value with a weighted sum of its
// neighborhood. For a 3 x 3 kernel K (k = 1, the "radius"):
//
//              k    k
//   out(r,c) = Σ    Σ   K(i+k, j+k) * in(r+i, c+j)
//             i=-k j=-k
//
// Blur, sharpen, emboss, and edge detection are the SAME loop with
// different weights. That's why a Kernel is just data.
//
// Kernel HAS A Matrix<double> (composition): the same template as the
// image's pixels, with a different T.
// -----------------------------------------------------------------------
class Kernel {
public:
    // Throws std::invalid_argument unless the matrix is square with an
    // odd size of at least 3 (3 x 3, 5 x 5, ...): a kernel needs a center.
    explicit Kernel(Matrix<double> weights);

    int size() const;                          // 3 for a 3 x 3 kernel
    double operator()(int r, int c) const;     // one weight
    double sum() const;                        // all weights added up

    // Convolves 'input' with this kernel and returns a new matrix of the
    // same size. Near the border, a neighbor that falls outside the
    // matrix uses the nearest edge value instead ("clamp to edge").
    Matrix<double> convolve(const Matrix<double>& input) const;

    // ---- Named kernels (static factory methods) ----
    static Kernel identity();       // no change            (done as the example)
    static Kernel boxBlur();        // simple average
    static Kernel gaussianBlur();   // weighted average, smoother
    static Kernel sharpen();
    static Kernel emboss();
    static Kernel sobelX();         // horizontal change (finds vertical edges)
    static Kernel sobelY();         // vertical change   (finds horizontal edges)

    // Prints the weights, one row per line (Matrix's operator<<).
    friend std::ostream& operator<<(std::ostream& os, const Kernel& k);

private:
    Matrix<double> weights_;
};
