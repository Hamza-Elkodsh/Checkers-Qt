// the check macros that every test file uses, and the counters of passed and failed checks.
#pragma once
#include <iostream>

static int g_passed = 0;
static int g_failed = 0;

// if the condition is false, print where it failed.
// the # sign turns the checked expression into text
// a backslash continues the macro on the next line
#define CHECK(cond)                                                                      \
    do {                                                                                 \
        if (cond) {                                                                      \
            ++g_passed;                                                                  \
        } else {                                                                         \
            ++g_failed;                                                                  \
            std::cout << "FAIL " << __FILE__ << ":" << __LINE__ << " " << #cond << "\n"; \
        }                                                                                \
    } while (0)

// passes only if the expression throws an exception of the given type
#define CHECK_THROWS(expr, ExType) \
    do {                           \
        bool caught = false;       \
        try {                      \
            expr;                  \
        } catch (const ExType&) {  \
            caught = true;         \
        } catch (...) {            \
        }                          \
        CHECK(caught);             \
    } while (0)
