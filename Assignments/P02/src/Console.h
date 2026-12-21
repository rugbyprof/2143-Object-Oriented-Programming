#pragma once

#include <iostream>
#include <string>

// -----------------------------------------------------------------------
// Console — colored terminal output.  (provided)
//
// Colors come from ANSI escape codes: printing "\033[31m" turns the text
// red, and "\033[0m" turns it back to normal. macOS Terminal, Linux
// terminals, Windows Terminal, and the VS Code terminal all understand
// them. (No library needed.)
//
// 'inline' lets a function or variable be DEFINED in a header that
// several .cpp files include. Without it, every .cpp that includes this
// header would get its own definition, and the linker would stop with
// "duplicate symbol printError" (the One Definition Rule).
// -----------------------------------------------------------------------
namespace ansi {
inline const std::string red    = "\033[31m";
inline const std::string green  = "\033[32m";
inline const std::string yellow = "\033[33m";
inline const std::string blue   = "\033[34m";
inline const std::string bold   = "\033[1m";
inline const std::string reset  = "\033[0m";
}  // namespace ansi

// "Error: <msg>" with a bold red label, to std::cerr.
inline void printError(const std::string& msg) {
    std::cerr << ansi::bold << ansi::red << "Error: " << ansi::reset << msg << "\n";
}

// "Warning: <msg>" with a yellow label, to std::cerr.
inline void printWarning(const std::string& msg) {
    std::cerr << ansi::yellow << "Warning: " << ansi::reset << msg << "\n";
}

// The usage lines, to std::cerr.
inline void printUsage() {
    std::cerr << ansi::red << "Usage: " << ansi::blue
              << "./battle <teams.txt> [--seed N] [--rounds N] [--animate] [--speed MS] [--play] [--hotseat]" << ansi::reset << "\n"
              << ansi::red << "       " << ansi::blue
              << "./battle --test" << ansi::reset << "\n";
}

// "<label> <value>" with a green label and a yellow value, to std::cout.
//   printStatus("Saved:", "out.png");
inline void printStatus(const std::string& label, const std::string& value) {
    std::cout << ansi::green << label << " " << ansi::yellow << value << ansi::reset << "\n";
}
