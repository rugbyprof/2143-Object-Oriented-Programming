// Args.cpp — provided: the P01 parser plus the P03 options.
// YOU add one option: --sobel / -e  (README Part 7).

#include "Args.h"
#include "Console.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

namespace {

// Everything in this unnamed namespace is private to Args.cpp.
// only silences "unused function" warnings until your
// parse() code calls these.

// Ends in .png, .jpg, .jpeg, or .bmp (any capitalization).
bool isImageFile(const std::string& filename) {
    std::string lower = filename;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    for (const std::string ext : {".png", ".jpg", ".jpeg", ".bmp"}) {
        if (lower.size() > ext.size() &&
            lower.compare(lower.size() - ext.size(), ext.size(), ext) == 0)
            return true;
    }
    return false;
}

// Prints the error and the usage, then ends the program with status 1.
// [[noreturn]] tells the compiler this function never returns.
[[noreturn]] void fail(const std::string& msg) {
    printError(msg);
    printUsage();
    std::exit(1);
}

// "--brighten=20" -> ("--brighten", "20");   "--sepia" -> ("--sepia", "")
std::pair<std::string, std::string> splitEq(const std::string& token) {
    size_t eq = token.find('=');
    if (eq == std::string::npos)
        return {token, ""};
    return {token.substr(0, eq), token.substr(eq + 1)};
}

// "--sepia" and "-g" look like options. "-20" and "-.5" are numbers.
bool looksLikeOption(const std::string& s) {
    return s.size() > 1 && s[0] == '-' &&
           !std::isdigit(static_cast<unsigned char>(s[1])) && s[1] != '.';
}

// The value of a valued option: the text after '=', or else the next
// token (which is removed from 'tokens').
std::string takeValue(const std::string& flag, const std::string& inlineValue,
                      std::vector<std::string>& tokens) {
    if (!inlineValue.empty())
        return inlineValue;
    if (tokens.empty())
        fail("'" + flag + "' requires a value");
    if (looksLikeOption(tokens.front()))
        fail("'" + flag + "' expected a value but got option '" + tokens.front() + "'");

    std::string value = tokens.front();
    tokens.erase(tokens.begin());
    return value;
}

// The whole text must be an integer: "20" and "-20" are fine; "twenty",
// "20abc", and "2.5" are not. On failure: fail() with a message that
// names the flag and the bad text.
int toInt(const std::string& flag, const std::string& text) {
    try {
        size_t used = 0;
        int n = std::stoi(text, &used);
        if (used != text.size())
            throw std::invalid_argument(text);
        return n;
    } catch (const std::exception&) {
        fail("invalid integer for '" + flag + "': '" + text + "'");
    }
}

// Same idea for a decimal number ("2.2", "0.5", "3"), using std::stod.
double toDouble(const std::string& flag, const std::string& text) {
    try {
        size_t used = 0;
        double x = std::stod(text, &used);
        if (used != text.size())
            throw std::invalid_argument(text);
        return x;
    } catch (const std::exception&) {
        fail("invalid number for '" + flag + "': '" + text + "'");
    }
}

}  // namespace

Args Args::parse(int argc, char* argv[]) {
    Args args;
    std::vector<std::string> tokens(argv + 1, argv + argc);

    // --test (alone) runs the unit tests; no image files are involved.
    if (tokens.size() == 1 && tokens.front() == "--test") {
        args.runTests = true;
        return args;
    }

    // ---- positional arguments ----
    if (tokens.empty())
        fail("input and output files are required");
    args.input = tokens.front();
    tokens.erase(tokens.begin());
    if (!isImageFile(args.input))
        fail("input must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.input + "'");

    if (tokens.empty())
        fail("output file is required");
    args.output = tokens.front();
    tokens.erase(tokens.begin());
    if (!isImageFile(args.output))
        fail("output must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.output + "'");

    // ---- options ----
    while (!tokens.empty()) {
        auto [flag, inlineValue] = splitEq(tokens.front());
        tokens.erase(tokens.begin());

        if (flag == "--grayscale" || flag == "-g") {
            args.order.push_back({"grayscale", 0});
        } else if (flag == "--sepia" || flag == "-s") {
            args.order.push_back({"sepia", 0});
        } else if (flag == "--invert" || flag == "-i") {
            args.order.push_back({"invert", 0});
        } else if (flag == "--brighten" || flag == "-b") {
            int n = toInt(flag, takeValue(flag, inlineValue, tokens));
            if (n < -255 || n > 255)
                fail("'" + flag + "' must be in [-255, 255]");
            args.order.push_back({"brighten", static_cast<double>(n)});
        } else if (flag == "--contrast" || flag == "-c") {
            int n = toInt(flag, takeValue(flag, inlineValue, tokens));
            if (n < -255 || n > 255)
                fail("'" + flag + "' must be in [-255, 255]");
            args.order.push_back({"contrast", static_cast<double>(n)});
        } else if (flag == "--gamma" || flag == "-y") {
            double g = toDouble(flag, takeValue(flag, inlineValue, tokens));
            if (g < 0.1 || g > 10.0)
                fail("'" + flag + "' must be in [0.1, 10]");
            args.order.push_back({"gamma", g});
        } else if (flag == "--flipH" || flag == "-h") {
            args.order.push_back({"flipH", 0});
        } else if (flag == "--flipV" || flag == "-v") {
            args.order.push_back({"flipV", 0});
        } else if (flag == "--rotate" || flag == "-r") {
            int n = toInt(flag, takeValue(flag, inlineValue, tokens));
            if (n != 0 && n != 90 && n != 180 && n != 270)
                fail("'" + flag + "' must be one of {0, 90, 180, 270}");
            args.order.push_back({"rotate", static_cast<double>(n)});
        } else if (flag == "--blur" || flag == "-l") {
            args.order.push_back({"blur", 0});
        } else if (flag == "--gaussian" || flag == "-n") {
            args.order.push_back({"gaussian", 0});
        } else if (flag == "--sharpen" || flag == "-k") {
            args.order.push_back({"sharpen", 0});
        } else if (flag == "--emboss" || flag == "-m") {
            args.order.push_back({"emboss", 0});
        // TODO (README Part 7): --sobel / -e
        } else if (flag == "--preset" || flag == "-p") {
            // Which preset names exist is the factory's business, not Args'.
            // An unknown name is reported when the pipeline is built.
            args.order.push_back({takeValue(flag, inlineValue, tokens), 0});
        } else if (flag == "--open") {
            args.open = true;
        } else {
            fail("unknown option '" + flag + "'");
        }
    }

    return args;
}

void Args::print() const {
    std::cout << "INPUT   : " << input << "\n";
    std::cout << "OUTPUT  : " << output << "\n";
    std::cout << "ORDER   :";
    for (const Operation& op : order)
        std::cout << " " << op.label();
    std::cout << "\n";
}
