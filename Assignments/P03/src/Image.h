#pragma once

#include "Color.h"
#include "Matrix.h"

#include <ostream>
#include <string>

// The pixel grid is a Matrix of Colors, indexed pixels(row, col).
using Grid = Matrix<Color>;

// -----------------------------------------------------------------------
// Image — an RGB image you can load, change, and save.  (provided)
//
// Compared with your P01 Image:
//   * the pixels are a Matrix<Color> (your Matrix.h) instead of a vector,
//     so width and height come from the matrix: one source of truth
//   * the six adjustment functions are GONE. Each became its own Filter
//     class (Adjust.h). Image is back to just being an image.
//   * pixels() hands the grid to filters, which may even change its
//     shape (Rotate)
// -----------------------------------------------------------------------
class Image {
public:
    // Throws std::invalid_argument if either dimension is less than 1.
    Image(int width, int height, const Color& fill = Color());

    // Throws std::runtime_error if the file can't be read.
    static Image load(const std::string& filename);

    // .jpg/.jpeg -> JPEG, .bmp -> BMP, anything else -> PNG.
    // Throws std::runtime_error if the file can't be written.
    void save(const std::string& filename, int jpegQuality = 90) const;

    int width() const;    // columns
    int height() const;   // rows

    // Bounds-checked (Matrix::at). Throws std::out_of_range.
    Color&       at(int row, int col);
    const Color& at(int row, int col) const;

    Grid&       pixels();
    const Grid& pixels() const;

    // Image(546 x 640)
    friend std::ostream& operator<<(std::ostream& os, const Image& img);

private:
    Grid pixels_;
};
