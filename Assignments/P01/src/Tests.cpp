// Tests.cpp — unit tests for Color and Image.
//
// The PROVIDED tests are written for you. They fail until your code is
// right, so use them as a checklist. Then write your own in yours()
// (see the README for how many and what kind).
//
//   ./build/imgtool --test        (run it from the P01 folder)

#include "Tests.h"

#include "Color.h"
#include "Image.h"
#include "Test.h"

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

// Applies 'adjust' to a 1 x 1 image holding 'before' and returns the pixel.
Color onePixel(const Color& before, const std::function<void(Image&)>& adjust) {
    Image img(1, 1, before);
    adjust(img);
    return img.at(0, 0);
}

// GOLDEN-IMAGE TEST: apply 'adjust' to the small test photo and compare it
// with a reference result made by the instructor's solution. Every channel
// of every pixel must be within 1 (different compilers may round a value
// that lands almost exactly on .5 differently).
void checkGolden(TestReport& t, const std::string& what,
                 const std::function<void(Image&)>& adjust, const std::string& expectedFile) {
    const std::string dir = "images/test/";
    Image actual = Image::load(dir + "hulda_small.png");
    adjust(actual);
    Image expected = Image::load(dir + "expected/" + expectedFile);

    if (actual.width() != expected.width() || actual.height() != expected.height()) {
        std::ostringstream detail;
        detail << "size is " << actual << ", expected " << expected;
        t.expect(what, false, detail.str());
        return;
    }
    int worst = 0, worstRow = 0, worstCol = 0;
    for (int row = 0; row < actual.height(); ++row)
        for (int col = 0; col < actual.width(); ++col)
            for (int ch = 0; ch < 3; ++ch) {
                int diff = std::abs(actual.at(row, col)[ch] - expected.at(row, col)[ch]);
                if (diff > worst) {
                    worst = diff;
                    worstRow = row;
                    worstCol = col;
                }
            }
    std::ostringstream detail;
    detail << "pixel (" << worstRow << ", " << worstCol << ") is "
           << actual.at(worstRow, worstCol) << ", expected " << expected.at(worstRow, worstCol);
    t.expect(what + " matches " + expectedFile, worst <= 1, detail.str());
}

void provided(TestReport& t) {
    t.group("Color", [&] {
        t.check("constructor clamps", Color(300, -5, 128), Color(255, 0, 128));
        t.check("gray(77)", Color::gray(77), Color(77, 77, 77));
        t.check("fromHex(\"#ff8000\")", Color::fromHex("#ff8000"), Color(255, 128, 0));
        t.check("fromHex(\"00FF7f\")", Color::fromHex("00FF7f"), Color(0, 255, 127));
        t.checkThrows<std::invalid_argument>("fromHex(\"#ff80\") throws",
                                             [] { Color::fromHex("#ff80"); });
        t.checkThrows<std::invalid_argument>("fromHex(\"#gg0000\") throws",
                                             [] { Color::fromHex("#gg0000"); });
        t.check("operator[](1) is green", Color(1, 2, 3)[1], 2);
        t.checkThrows<std::out_of_range>("operator[](3) throws", [] { Color(1, 2, 3)[3]; });
        t.check("luminance of pure red", Color(255, 0, 0).luminance(), 76);
        t.check("luminance of gray 254 is 254", Color::gray(254).luminance(), 254);
        t.check("Color + Color clamps", Color(200, 100, 50) + Color(100, 100, 100),
                Color(255, 200, 150));
        t.check("Color - Color clamps", Color(50, 100, 150) - Color(100, 50, 50),
                Color(0, 50, 100));
        t.check("Color + int clamps", Color(250, 10, 0) + 10, Color(255, 20, 10));
        t.check("Color * 0.5 rounds", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
        t.check("0.5 * Color", 0.5 * Color(200, 100, 51), Color(100, 50, 26));
        t.check("operator!=", Color(1, 2, 3) != Color(1, 2, 4), true);

        std::ostringstream out;
        out << Color(255, 128, 0);
        t.check("operator<<", out.str(), std::string("rgb(255, 128, 0)"));
    });

    t.group("Image basics", [&] {
        Image img(3, 2);
        t.check("width", img.width(), 3);
        t.check("height", img.height(), 2);
        t.check("new pixels are black", img.at(1, 2), Color());
        t.check("fill color", Image(2, 2, Color(9, 8, 7)).at(1, 1), Color(9, 8, 7));
        t.checkThrows<std::invalid_argument>("Image(0, 5) throws", [] { Image(0, 5); });
        t.checkThrows<std::out_of_range>("at(2, 0) throws (only rows 0-1)",
                                         [&] { img.at(2, 0); });
        t.checkThrows<std::out_of_range>("at(0, -1) throws", [&] { img.at(0, -1); });

        img.at(1, 2) = Color(10, 20, 30);
        t.check("at() can change a pixel", img.at(1, 2), Color(10, 20, 30));

        Image copy = img;                   // Rule of Zero: vector copies itself
        img.at(1, 2) = Color(99, 99, 99);
        t.check("a copy is independent", copy.at(1, 2), Color(10, 20, 30));

        std::ostringstream out;
        out << img;
        t.check("operator<<", out.str(), std::string("Image(3 x 2)"));
    });

    t.group("Load and save", [&] {
        Image img = Image::load("images/test/hulda_small.png");
        t.check("load: width", img.width(), 136);
        t.check("load: height", img.height(), 160);
        t.checkThrows<std::runtime_error>("load: missing file throws",
                                          [] { Image::load("images/nope.png"); });

        Image tiny(2, 1);
        tiny.at(0, 0) = Color(255, 0, 0);
        tiny.at(0, 1) = Color(0, 0, 255);
        tiny.save("test_roundtrip.png");
        Image back = Image::load("test_roundtrip.png");
        std::remove("test_roundtrip.png");
        t.check("save then load: pixel (0, 0)", back.at(0, 0), Color(255, 0, 0));
        t.check("save then load: pixel (0, 1)", back.at(0, 1), Color(0, 0, 255));
        t.checkThrows<std::runtime_error>("save: bad folder throws",
                                          [&] { tiny.save("no/such/folder/x.png"); });
    });

    t.group("Adjustments on one pixel", [&] {
        t.check("grayscale", onePixel({100, 150, 200}, [](Image& i) { i.grayscale(); }),
                Color::gray(141));
        t.check("sepia", onePixel({50, 100, 150}, [](Image& i) { i.sepia(); }),
                Color(125, 111, 87));
        t.check("sepia of white", onePixel({255, 255, 255}, [](Image& i) { i.sepia(); }),
                Color(255, 255, 239));
        t.check("invert", onePixel({10, 20, 30}, [](Image& i) { i.invert(); }),
                Color(245, 235, 225));
        t.check("brighten(-30)", onePixel({20, 100, 250}, [](Image& i) { i.brighten(-30); }),
                Color(0, 70, 220));
        t.check("contrast(0) changes nothing",
                onePixel({37, 128, 200}, [](Image& i) { i.contrast(0); }), Color(37, 128, 200));
        t.check("contrast(100)", onePixel({100, 128, 200}, [](Image& i) { i.contrast(100); }),
                Color(65, 128, 255));
        t.check("gamma(1) changes nothing",
                onePixel({37, 128, 200}, [](Image& i) { i.gamma(1.0); }), Color(37, 128, 200));
        t.check("gamma(2.2)", onePixel({0, 128, 255}, [](Image& i) { i.gamma(2.2); }),
                Color(0, 186, 255));
        t.checkThrows<std::invalid_argument>("gamma(0) throws",
                                             [] { Image(1, 1).gamma(0); });
    });

    t.group("Golden images (whole photo)", [&] {
        checkGolden(t, "grayscale", [](Image& i) { i.grayscale(); }, "grayscale.png");
        checkGolden(t, "sepia", [](Image& i) { i.sepia(); }, "sepia.png");
        checkGolden(t, "invert", [](Image& i) { i.invert(); }, "invert.png");
        checkGolden(t, "brighten(40)", [](Image& i) { i.brighten(40); }, "brighten40.png");
        checkGolden(t, "contrast(60)", [](Image& i) { i.contrast(60); }, "contrast60.png");
        checkGolden(t, "gamma(2.2)", [](Image& i) { i.gamma(2.2); }, "gamma2.2.png");
    });
}

void yours(TestReport& t) {
    t.group("Your tests", [&] {
        // TODO: at least 8 tests of your own. See the README for what to cover.
        (void)t;
    });
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    return t.summary();
}
