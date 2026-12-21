#pragma once

#include "Console.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>

// -----------------------------------------------------------------------
// TestReport — a tiny unit-test helper.  (provided)
//
//   t.check("2 + 2", 2 + 2, 4);
//   t.check("orange + 20", Color(255, 128, 0) + 20, Color(255, 148, 20));
//   t.checkNear("0.1 + 0.2", 0.1 + 0.2, 0.3);
//   t.checkThrows<std::out_of_range>("at(9, 9)", [&] { img.at(9, 9); });
//   t.expect("image is wide", img.width() > img.height(), "it isn't");
//
// check() and checkThrows() are FUNCTION TEMPLATES (week 12). You don't
// need to understand how they work yet to use them. One check() works for
// ints, Colors, strings: any two values that can be compared with == and
// printed with <<. That is also why your Color needs operator== and
// operator<< before Color tests will even compile.
//
// group("name", [&] { ... }) runs a block of checks. If something in the
// block throws an exception the block didn't expect, the group records
// one FAIL and the remaining groups still run.
// -----------------------------------------------------------------------
class TestReport {
public:
    template <typename A, typename E>
    void check(const std::string& what, const A& actual, const E& expected) {
        if (actual == expected) {
            pass(what);
        } else {
            std::ostringstream detail;
            detail << "expected " << expected << ", got " << actual;
            fail(what, detail.str());
        }
    }

    void expect(const std::string& what, bool ok, const std::string& detailIfFailed) {
        if (ok)
            pass(what);
        else
            fail(what, detailIfFailed);
    }

    // For doubles: exact == is unreliable (0.1 + 0.2 is not exactly 0.3).
    void checkNear(const std::string& what, double actual, double expected,
                   double tolerance = 1e-9) {
        std::ostringstream detail;
        detail << "expected " << expected << ", got " << actual;
        expect(what, std::abs(actual - expected) <= tolerance, detail.str());
    }

    template <typename Exception, typename F>
    void checkThrows(const std::string& what, F code) {
        try {
            code();
            fail(what, "expected an exception, nothing was thrown");
        } catch (const Exception&) {
            pass(what);
        } catch (...) {
            fail(what, "threw the wrong kind of exception");
        }
    }

    template <typename F>
    void group(const std::string& name, F body) {
        std::cout << ansi::bold << "-- " << name << ansi::reset << "\n";
        try {
            body();
        } catch (const std::exception& e) {
            fail(name, std::string("unexpected exception: ") + e.what());
        }
    }

    // Prints the totals. Returns true if nothing failed.
    bool summary() const {
        std::ostringstream line;
        line << passed_ << " passed, " << failed_ << " failed";
        printStatus(failed_ == 0 ? "ALL PASS:" : "SOME FAIL:", line.str());
        return failed_ == 0;
    }

private:
    int passed_ = 0;
    int failed_ = 0;

    void pass(const std::string& what) {
        ++passed_;
        std::cout << ansi::green << "PASS " << ansi::reset << what << "\n";
    }

    void fail(const std::string& what, const std::string& detail) {
        ++failed_;
        std::cout << ansi::bold << ansi::red << "FAIL " << ansi::reset << what << ": "
                  << detail << "\n";
    }
};
