// Args.cpp — YOU write toInt, toDouble, Args::parse, and Args::print.
// The other helpers are provided.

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
// [[maybe_unused]] only silences "unused function" warnings until your
// parse() code calls these.

// ---- provided helpers ----

// Ends in .png, .jpg, .jpeg, or .bmp (any capitalization).
[[maybe_unused]] bool isImageFile(const std::string& filename) {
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
[[maybe_unused]] std::pair<std::string, std::string> splitEq(const std::string& token) {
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
[[maybe_unused]] std::string takeValue(const std::string& flag, const std::string& inlineValue,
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

// ---- YOU write these two ----

// The whole text must be an integer: "20" and "-20" are fine; "twenty",
// "20abc", and "2.5" are not. On failure: fail() with a message that
// names the flag and the bad text.
[[maybe_unused]] int toInt(const std::string& flag, const std::string& text) {
    // TODO: std::stoi(text, &used), then check used == text.size()
    (void)flag;
    (void)text;
    return 0;
}

// Same idea for a decimal number ("2.2", "0.5", "3"), using std::stod.
[[maybe_unused]] double toDouble(const std::string& flag, const std::string& text) {
    // TODO: std::stod(text, &used), then check used == text.size()
    (void)flag;
    (void)text;
    return 0.0;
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

    // TODO: positional arguments, then a loop over the options (see README Part 4).
    fail("Args::parse is not finished yet (README Part 4)");

    return args;
}

void Args::print() const {
    // TODO: INPUT / OUTPUT / ORDER lines (see README Part 4)
}
