// Image.cpp — YOU implement the functions marked TODO.

#include "Image.h"

#include "stb_image.h"         // declarations only (see stb_impl.cpp)
#include "stb_image_write.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <string>

namespace {

// ---- provided ----

// ".PNG" -> ".png"; no dot -> ""
[[maybe_unused]] std::string lowerExtension(const std::string& filename) {
    size_t dot = filename.rfind('.');
    if (dot == std::string::npos)
        return "";
    std::string ext = filename.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return ext;
}

// Rounds a double to the nearest int (2.5 -> 3, -2.5 -> -3).
[[maybe_unused]] int roundToInt(double x) {
    return static_cast<int>(std::lround(x));
}

}  // namespace

// ---- construction and access ----

Image::Image(int width, int height, const Color& fill)
    : width_(width), height_(height) {
    // TODO: throw std::invalid_argument if width or height is less than 1
    pixels_.assign(static_cast<size_t>(width) * height, fill);
}

int Image::width() const { return width_; }
int Image::height() const { return height_; }

size_t Image::index(int row, int col) const {
    // TODO: throw std::out_of_range (say which row/col, and the image size)
    //       if (row, col) is outside the image
    return static_cast<size_t>(row) * width_ + col;
}

Color& Image::at(int row, int col) { return pixels_[index(row, col)]; }
const Color& Image::at(int row, int col) const { return pixels_[index(row, col)]; }

std::ostream& operator<<(std::ostream& os, const Image& img) {
    (void)img;
    return os;   // TODO: Image(546 x 640)
}

// ---- load and save ----

Image Image::load(const std::string& filename) {
    // TODO: see README Part 2. stbi_load inside a std::unique_ptr whose
    //       deleter is stbi_image_free; throw std::runtime_error on failure.
    (void)filename;
    return Image(1, 1);
}

void Image::save(const std::string& filename, int jpegQuality) const {
    // TODO: see README Part 2. Flatten to bytes r,g,b,r,g,b,...; pick the
    //       writer by extension; throw std::runtime_error if it returns 0.
    (void)filename;
    (void)jpegQuality;
}

// ---- adjustments (README Part 3 has every formula) ----

void Image::grayscale() {
    // TODO: every pixel becomes Color::gray(its luminance)
}

void Image::sepia() {
    // TODO: the sepia matrix; round each result with roundToInt
}

void Image::invert() {
    // TODO: every channel c becomes 255 - c (hint: Color's operator-)
}

void Image::brighten(int amount) {
    (void)amount;   // TODO: add amount to every channel (hint: Color's operator+)
}

void Image::contrast(int amount) {
    (void)amount;   // TODO: F = 259(C + 255) / (255(259 - C));  c' = F(c - 128) + 128
}

void Image::gamma(double g) {
    (void)g;   // TODO: throw if g <= 0; c' = 255 * (c / 255)^(1/g)  (std::pow)
}
