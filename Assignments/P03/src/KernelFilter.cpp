// KernelFilter.cpp — provided. Read it: it's the Adapter in action.

#include "KernelFilter.h"

#include <cmath>
#include <utility>

KernelFilter::KernelFilter(Kernel kernel, std::string name)
    : kernel_(std::move(kernel)), name_(std::move(name)) {}

std::string KernelFilter::name() const { return name_; }

void KernelFilter::apply(Grid& pixels) {
    const int rows = pixels.rows();
    const int cols = pixels.cols();

    // 1. Split: one Matrix<double> per channel.
    Matrix<double> red(rows, cols), green(rows, cols), blue(rows, cols);
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            red(r, c) = pixels(r, c).r();
            green(r, c) = pixels(r, c).g();
            blue(r, c) = pixels(r, c).b();
        }
    }

    // 2. Convolve each channel with the same kernel.
    red = kernel_.convolve(red);
    green = kernel_.convolve(green);
    blue = kernel_.convolve(blue);

    // 3. Merge. The sums stayed in double the whole time, and are rounded
    //    and clamped ONCE, here. (Clamping partway through a sum would be
    //    wrong: sharpen's -1 weights would get clamped to 0.)
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            pixels(r, c) = Color(static_cast<int>(std::lround(red(r, c))),
                                 static_cast<int>(std::lround(green(r, c))),
                                 static_cast<int>(std::lround(blue(r, c))));
        }
    }
}
