// main.cpp — P01 driver.  (provided, do not modify)
//
//   ./imgtool --test                       run the unit tests
//   ./imgtool in.png out.png [options]     load, adjust, save

#include "Args.h"
#include "Console.h"
#include "Image.h"
#include "Platform.h"
#include "Tests.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

// Anything with an operator<< becomes a string: toString(img) -> "Image(546 x 640)"
template <typename T>
std::string toString(const T& value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

// Applies one operation to the image.
//
// Look at the shape of this function. Every new operation needs another
// branch here, another flag in Args, AND another member function in
// Image, so Image grows forever. P03 replaces this chain with filter
// classes and a factory, and none of those three places changes again.
void applyOperation(Image& img, const Operation& op) {
    if (op.name == "grayscale")
        img.grayscale();
    else if (op.name == "sepia")
        img.sepia();
    else if (op.name == "invert")
        img.invert();
    else if (op.name == "brighten")
        img.brighten(static_cast<int>(op.value));
    else if (op.name == "contrast")
        img.contrast(static_cast<int>(op.value));
    else if (op.name == "gamma")
        img.gamma(op.value);
    else
        throw std::logic_error("no operation named '" + op.name + "'");
}

}  // namespace

int main(int argc, char* argv[]) {
    Args args = Args::parse(argc, argv);
    if (args.runTests)
        return runAllTests() ? 0 : 1;

    args.print();
    std::cout << "\n";

    // Image reports problems by THROWING. main decides what to do about
    // them: print the message and exit with status 1.
    try {
        Image img = Image::load(args.input);
        printStatus("Loaded:", toString(img));

        for (const Operation& op : args.order) {
            applyOperation(img, op);
            printStatus("Applied:", op.label());
        }

        img.save(args.output);
        printStatus("Saved:", args.output);

        if (args.open && !openInDefaultViewer(args.output))
            printWarning("could not open an image viewer (no display?)");

    } catch (const std::exception& e) {
        printError(e.what());
        return 1;
    }
    return 0;
}
