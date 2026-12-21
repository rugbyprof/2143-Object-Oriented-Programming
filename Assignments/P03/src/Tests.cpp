// Tests.cpp — unit tests for Matrix, the filters, Kernel, Pipeline, and
// the factory.
//
// The PROVIDED tests fail until your code is right: use them as a
// checklist. Then write your own in yours() (see the README).
//
//   ./build/imgtool --test        (run it from the P03 folder)

#include "Tests.h"

#include "Adjust.h"
#include "Color.h"
#include "FilterFactory.h"
#include "Geometry.h"
#include "Image.h"
#include "Kernel.h"
#include "Matrix.h"
#include "Pipeline.h"
#include "Test.h"

#include <cstdlib>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

// Runs one filter on a 1 x 1 grid holding 'before' and returns the pixel.
Color onePixel(const Color& before, Filter&& filter) {
    Grid g(1, 1, before);
    filter.apply(g);
    return g(0, 0);
}

// A 2 x 3 grid whose pixels are gray 1..6, row by row:
//   1 2 3
//   4 5 6
Grid numbered() {
    return Grid(2, 3, {Color::gray(1), Color::gray(2), Color::gray(3),
                       Color::gray(4), Color::gray(5), Color::gray(6)});
}

// GOLDEN-IMAGE TEST: run the filter for 'op' on the small test photo and
// compare with the instructor's result, allowing a difference of 1 per
// channel (compilers may round a value that lands almost exactly on .5
// differently).
void checkGolden(TestReport& t, const Operation& op, const std::string& expectedFile) {
    const std::string dir = "images/test/";
    Image actual = Image::load(dir + "hulda_small.png");
    FilterFactory::create(op)->apply(actual.pixels());
    Image expected = Image::load(dir + "expected/" + expectedFile);

    const std::string what = op.label() + " matches " + expectedFile;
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
    t.expect(what, worst <= 1, detail.str());
}

void provided(TestReport& t) {
    t.group("Matrix<int>", [&] {
        Matrix<int> m(2, 3, {1, 2, 3,
                             4, 5, 6});
        t.check("rows", m.rows(), 2);
        t.check("cols", m.cols(), 3);
        t.check("at(1, 2)", m.at(1, 2), 6);
        t.checkThrows<std::out_of_range>("at(2, 0) throws", [&] { m.at(2, 0); });
        t.checkThrows<std::out_of_range>("at(0, -1) throws", [&] { m.at(0, -1); });
        t.checkThrows<std::invalid_argument>("wrong number of values throws",
                                             [] { Matrix<int>(2, 2, {1, 2, 3}); });
        t.check("empty() on a 0 x 0", Matrix<int>().empty(), true);
        t.check("empty() on a 2 x 3", m.empty(), false);

        Matrix<int> doubled = m;
        doubled.forEach([](int& x) { x *= 2; });
        t.check("forEach doubles", doubled, Matrix<int>(2, 3, {2, 4, 6, 8, 10, 12}));
        t.check("the original is unchanged", m.at(0, 0), 1);
        t.check("operator!= on different shapes", Matrix<int>(1, 2) != Matrix<int>(2, 1), true);

        int total = 0;
        for (int x : m)
            total += x;
        t.check("range-for visits every element", total, 21);

        std::ostringstream out;
        out << m;
        t.check("operator<<", out.str(), std::string("[1, 2, 3]\n[4, 5, 6]"));
    });

    t.group("Pixel filters", [&] {
        t.check("Grayscale", onePixel({100, 150, 200}, Grayscale()), Color::gray(141));
        t.check("Sepia", onePixel({50, 100, 150}, Sepia()), Color(125, 111, 87));
        t.check("Invert", onePixel({10, 20, 30}, Invert()), Color(245, 235, 225));
        t.check("Brighten(-30)", onePixel({20, 100, 250}, Brighten(-30)), Color(0, 70, 220));
        t.check("Contrast(100)", onePixel({100, 128, 200}, Contrast(100)), Color(65, 128, 255));
        t.check("Gamma(2.2)", onePixel({0, 128, 255}, Gamma(2.2)), Color(0, 186, 255));
        t.checkThrows<std::invalid_argument>("Contrast(300) throws", [] { Contrast(300); });
        t.checkThrows<std::invalid_argument>("Gamma(0) throws", [] { Gamma(0); });
        t.check("Gamma name", Gamma(2.2).name(), std::string("gamma(2.2)"));
    });

    t.group("Geometry filters", [&] {
        Grid g = numbered();
        FlipH().apply(g);
        t.check("FlipH", g, Grid(2, 3, {Color::gray(3), Color::gray(2), Color::gray(1),
                                        Color::gray(6), Color::gray(5), Color::gray(4)}));
        g = numbered();
        FlipV().apply(g);
        t.check("FlipV", g, Grid(2, 3, {Color::gray(4), Color::gray(5), Color::gray(6),
                                        Color::gray(1), Color::gray(2), Color::gray(3)}));
        g = numbered();
        Rotate(90).apply(g);
        t.check("Rotate(90): 3 rows x 2 cols, clockwise", g,
                Grid(3, 2, {Color::gray(4), Color::gray(1),
                            Color::gray(5), Color::gray(2),
                            Color::gray(6), Color::gray(3)}));
        g = numbered();
        Rotate(270).apply(g);
        t.check("Rotate(270)", g,
                Grid(3, 2, {Color::gray(3), Color::gray(6),
                            Color::gray(2), Color::gray(5),
                            Color::gray(1), Color::gray(4)}));
        g = numbered();
        Rotate(180).apply(g);
        Grid flippedBoth = numbered();
        FlipH().apply(flippedBoth);
        FlipV().apply(flippedBoth);
        t.check("Rotate(180) == FlipH + FlipV", g, flippedBoth);
        t.checkThrows<std::invalid_argument>("Rotate(45) throws", [] { Rotate(45); });
    });

    t.group("Kernel", [&] {
        t.checkNear("boxBlur sums to 1", Kernel::boxBlur().sum(), 1.0);
        t.checkNear("gaussianBlur sums to 1", Kernel::gaussianBlur().sum(), 1.0);
        t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);
        t.checkNear("sobelX sums to 0", Kernel::sobelX().sum(), 0.0);
        t.checkNear("gaussianBlur center is 4/16", Kernel::gaussianBlur()(1, 1), 0.25);
        t.checkThrows<std::invalid_argument>("2 x 2 kernel throws",
                                             [] { Kernel(Matrix<double>(2, 2)); });
        t.checkThrows<std::invalid_argument>("3 x 5 kernel throws",
                                             [] { Kernel(Matrix<double>(3, 5)); });

        Matrix<double> in(2, 3, {1, 2, 3,
                                 4, 5, 6});
        t.check("convolve with identity changes nothing", Kernel::identity().convolve(in), in);

        // Clamp to edge: in a 1 x 3 row {0, 0, 9}, the 3 x 3 neighborhood of
        // column 2 is columns {1, 2, 2} in three copies of row 0.
        Matrix<double> row(1, 3, {0, 0, 9});
        Matrix<double> blurred = Kernel::boxBlur().convolve(row);
        t.checkNear("box blur at the left edge", blurred(0, 0), 0.0);
        t.checkNear("box blur in the middle", blurred(0, 1), 3.0);
        t.checkNear("box blur at the right edge (clamped)", blurred(0, 2), 6.0);

        std::ostringstream out;
        out << Kernel::identity();
        t.check("operator<<", out.str(), std::string("[0, 0, 0]\n[0, 1, 0]\n[0, 0, 0]"));
    });

    t.group("Pipeline (Composite)", [&] {
        Pipeline empty;
        t.check("no filters", empty.steps(), std::string("(none)"));
        empty.add(nullptr);
        t.check("add(nullptr) is ignored", empty.size(), 0);

        auto inner = std::make_unique<Pipeline>("inner");
        inner->add(std::make_unique<Invert>());
        Pipeline outer("outer");
        outer.add(std::make_unique<Brighten>(10));
        outer.add(std::move(inner));
        t.check("size counts a nested pipeline once", outer.size(), 2);
        t.check("nested name", outer.name(), std::string("outer[brighten(10) -> inner[invert]]"));

        Grid g(1, 1, Color(0, 0, 0));
        outer.apply(g);   // brighten 10 -> (10,10,10), then invert -> (245,245,245)
        t.check("applies in order", g(0, 0), Color(245, 245, 245));
    });

    t.group("FilterFactory", [&] {
        t.check("create rotate(90)", FilterFactory::create({"rotate", 90})->name(),
                std::string("rotate(90)"));
        t.check("create gaussian", FilterFactory::create({"gaussian", 0})->name(),
                std::string("gaussian"));
        t.checkThrows<std::invalid_argument>("unknown name throws",
                                             [] { FilterFactory::create({"nope", 0}); });
        t.check("vintage preset", FilterFactory::create({"vintage", 0})->name(),
                std::string("vintage[sepia -> contrast(-30) -> gamma(1.3)]"));
    });

    t.group("Sobel (yours, from scratch)", [&] {
        // Left half black, right half white: one vertical edge in the middle.
        Grid g(3, 4, Color::gray(0));
        for (int r = 0; r < 3; ++r) {
            g(r, 2) = Color::gray(255);
            g(r, 3) = Color::gray(255);
        }
        FilterFactory::create({"sobel", 0})->apply(g);
        t.check("flat area at the left is black", g(1, 0), Color::gray(0));
        t.check("the edge is white", g(1, 1), Color::gray(255));
        t.check("the edge is white (other side)", g(1, 2), Color::gray(255));
        t.check("flat area at the right is black", g(1, 3), Color::gray(0));
    });

    t.group("Golden images (whole photo)", [&] {
        checkGolden(t, {"gaussian", 0}, "gaussian.png");
        checkGolden(t, {"sharpen", 0}, "sharpen.png");
        checkGolden(t, {"emboss", 0}, "emboss.png");
        checkGolden(t, {"sobel", 0}, "sobel.png");
        checkGolden(t, {"rotate", 90}, "rotate90.png");
        checkGolden(t, {"sketch", 0}, "sketch.png");
        checkGolden(t, {"vintage", 0}, "vintage.png");
    });
}

void yours(TestReport& t) {
    t.group("Your tests", [&] {
        // TODO: at least 10 tests of your own. See the README for what to cover.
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
