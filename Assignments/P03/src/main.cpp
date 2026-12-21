// main.cpp — P03 driver.  (provided, do not modify)
//
//   ./imgtool --test                       run the unit tests
//   ./imgtool in.png out.png [options]     load, filter, save
//
// Compare with P01's main.cpp: the if/else chain of operation names is
// gone. Every filter, from grayscale to a whole preset, arrives through
// the factory as a plain Filter, and the pipeline runs them in order.

#include "Args.h"
#include "Console.h"
#include "FilterFactory.h"
#include "Image.h"
#include "Pipeline.h"
#include "Platform.h"
#include "Tests.h"

#include <exception>
#include <iostream>
#include <sstream>

namespace {

template <typename T>
std::string toString(const T& value) {
    std::ostringstream out;
    out << value;
    return out.str();
}

}  // namespace

int main(int argc, char* argv[]) {
    Args args = Args::parse(argc, argv);
    if (args.runTests)
        return runAllTests() ? 0 : 1;

    args.print();
    std::cout << "\n";

    try {
        Image img = Image::load(args.input);
        printStatus("Loaded:", toString(img));

        Pipeline pipeline;
        for (const Operation& op : args.order)
            pipeline.add(FilterFactory::create(op));

        printStatus("Filters:", pipeline.steps());
        pipeline.apply(img.pixels());
        printStatus("Result:", toString(img));   // rotate may change the size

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
