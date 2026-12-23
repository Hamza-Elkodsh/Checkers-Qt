// tests of the stack.
#include <iostream>
#include <stdexcept>
#include <string>
#include "test_utils.h"
#include "../joe/Stack.h"

void test_new_stack_is_empty() {
    joe::Stack<int> s;
    CHECK(s.isEmpty());
    CHECK(s.getSize() == 0);
}

void test_push_and_top() {
    joe::Stack<int> s;
    s.push(1);
    CHECK(s.top() == 1);
    s.push(2);
    CHECK(s.top() == 2);
    CHECK(s.getSize() == 2);
}

void test_pop_is_lifo() {
    joe::Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    CHECK(s.pop() == 3);
    CHECK(s.pop() == 2);
    CHECK(s.getSize() == 1);
    CHECK(s.pop() == 1);
    CHECK(s.isEmpty());
}

void test_pop_and_top_on_empty_throw() {
    joe::Stack<int> s;
    CHECK_THROWS(s.pop(), std::runtime_error);
    CHECK_THROWS(s.top(), std::runtime_error);
}

void test_top_returns_reference() {
    joe::Stack<int> s;
    s.push(1);
    s.top() = 9;
    CHECK(s.top() == 9);
}

void test_clear_then_reuse() {
    joe::Stack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    CHECK(s.isEmpty());
    s.push(5);
    CHECK(s.top() == 5);
}

void test_copy_is_independent() {
    joe::Stack<int> a;
    a.push(1);
    a.push(2);
    joe::Stack<int> b = a;
    b.push(3);
    b.pop();
    b.pop();
    CHECK(a.getSize() == 2);
    CHECK(a.top() == 2);
    CHECK(b.top() == 1);
    joe::Stack<int> c;
    c.push(7);
    c = a;
    CHECK(c.getSize() == 2);
}

void test_strings() {
    joe::Stack<std::string> s;
    s.push("x");
    s.push("y");
    CHECK(s.pop() == "y");
}

int main() {
    test_new_stack_is_empty();
    test_push_and_top();
    test_pop_is_lifo();
    test_pop_and_top_on_empty_throw();
    test_top_returns_reference();
    test_clear_then_reuse();
    test_copy_is_independent();
    test_strings();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
