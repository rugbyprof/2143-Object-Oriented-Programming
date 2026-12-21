// Image.cpp — provided (your P01 Image, moved onto Matrix<Color>).

#include "Image.h"

#include "stb_image.h"
#include "stb_image_write.h"

#include <algorithm>
#include <cctype>
#include <memory>
#include <stdexcept>
#include <vector>

namespace {

std::string lowerExtension(const std::string& filename) {
    size_t dot = filename.rfind('.');
    if (dot == std::string::npos)
        return "";
    std::string ext = filename.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return ext;
}

}  // namespace

Image::Image(int width, int height, const Color& fill) {
    if (width < 1 || height < 1)
        throw std::invalid_argument("Image size must be at least 1 x 1, not " +
                                    std::to_string(width) + " x " + std::to_string(height));
    pixels_ = Grid(height, width, fill);   // rows, cols
}

Image Image::load(const std::string& filename) {
    int w = 0, h = 0, channelsInFile = 0;

    // RAII: unique_ptr frees stb's buffer on every path out of this function.
    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> data(
        stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3),
        &stbi_image_free);

    if (!data)
        throw std::runtime_error("cannot read image '" + filename + "'");

    Image img(w, h);
    const unsigned char* bytes = data.get();
    size_t i = 0;
    img.pixels_.forEach([&](Color& c) {          // row-major, same order as the bytes
        c = Color(bytes[i], bytes[i + 1], bytes[i + 2]);
        i += 3;
    });
    return img;
}

void Image::save(const std::string& filename, int jpegQuality) const {
    const int w = width();
    const int h = height();

    std::vector<unsigned char> bytes;
    bytes.reserve(static_cast<size_t>(w) * h * 3);
    for (const Color& c : pixels_) {             // Matrix begin()/end()
        bytes.push_back(static_cast<unsigned char>(c.r()));
        bytes.push_back(static_cast<unsigned char>(c.g()));
        bytes.push_back(static_cast<unsigned char>(c.b()));
    }

    const std::string ext = lowerExtension(filename);
    int ok = 0;
    if (ext == ".jpg" || ext == ".jpeg")
        ok = stbi_write_jpg(filename.c_str(), w, h, 3, bytes.data(), jpegQuality);
    else if (ext == ".bmp")
        ok = stbi_write_bmp(filename.c_str(), w, h, 3, bytes.data());
    else
        ok = stbi_write_png(filename.c_str(), w, h, 3, bytes.data(), w * 3);

    if (!ok)
        throw std::runtime_error("cannot write image '" + filename + "'");
}

int Image::width() const { return pixels_.cols(); }
int Image::height() const { return pixels_.rows(); }

Color& Image::at(int row, int col) { return pixels_.at(row, col); }
const Color& Image::at(int row, int col) const { return pixels_.at(row, col); }

Grid& Image::pixels() { return pixels_; }
const Grid& Image::pixels() const { return pixels_; }

std::ostream& operator<<(std::ostream& os, const Image& img) {
    return os << "Image(" << img.width() << " x " << img.height() << ")";
}
