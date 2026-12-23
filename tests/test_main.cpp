// the first test file: tries out the check macro.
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

int main() {
    CHECK(1 + 1 == 2);    // should pass
    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
