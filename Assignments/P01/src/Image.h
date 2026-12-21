#pragma once

#include "Color.h"

#include <ostream>
#include <string>
#include <vector>

// -----------------------------------------------------------------------
// Image — an RGB image you can load, adjust, and save.
// (header provided; YOU implement Image.cpp)
//
// INVARIANT: width_ >= 1, height_ >= 1, and pixels_ holds exactly
// width_ * height_ Colors. The members are private, and every function
// keeps that true, so no code outside the class can break it.
//
// Storage: ONE vector, row by row ("row-major"). Pixel (row, col) lives
// at pixels_[row * width_ + col]:
//
//          col 0   col 1   col 2
//   row 0  [0]     [1]     [2]
//   row 1  [3]     [4]     [5]        (width_ = 3, height_ = 2)
//
// Rule of Zero: Image has no destructor, copy constructor, or assignment
// operator. Its only resource is a std::vector, which already copies,
// moves, and frees itself correctly, so the compiler-generated versions
// are right. Copying an Image makes a completely independent image.
// -----------------------------------------------------------------------
class Image {
public:
    // A width x height image, every pixel 'fill' (black by default).
    // Throws std::invalid_argument if either dimension is less than 1.
    Image(int width, int height, const Color& fill = Color());

    // Static factory: reads a PNG, JPEG, or BMP file.
    // Throws std::runtime_error if the file can't be read.
    static Image load(const std::string& filename);

    // .jpg/.jpeg -> JPEG, .bmp -> BMP, anything else -> PNG.
    // Throws std::runtime_error if the file can't be written.
    void save(const std::string& filename, int jpegQuality = 90) const;

    int width() const;    // columns
    int height() const;   // rows

    // Bounds-checked. Throws std::out_of_range.
    Color&       at(int row, int col);
    const Color& at(int row, int col) const;

    // ---- Adjustments: each applies a published formula to every pixel ----
    void grayscale();             // ITU-R BT.601 luma
    void sepia();                 // standard sepia-tone matrix
    void invert();                // photographic negative
    void brighten(int amount);    // add amount to every channel
    void contrast(int amount);    // amount in [-255, 255]; 0 = no change
    void gamma(double g);         // g > 0; 1 = no change; throws std::invalid_argument

    // Image(546 x 640)
    friend std::ostream& operator<<(std::ostream& os, const Image& img);

private:
    int width_ = 0;
    int height_ = 0;
    std::vector<Color> pixels_;

    // Position of (row, col) in pixels_. Throws std::out_of_range.
    size_t index(int row, int col) const;
};
