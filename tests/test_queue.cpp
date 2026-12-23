// tests of the queue.
#include <iostream>
#include <stdexcept>
#include <string>
#include "test_utils.h"
#include "../joe/Queue.h"

void test_new_queue_is_empty() {
    joe::Queue<int> q;
    CHECK(q.isEmpty());
    CHECK(q.getSize() == 0);
}

void test_enqueue_and_front() {
    joe::Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    CHECK(q.front() == 1);    // the oldest item is at the front
    CHECK(q.getSize() == 2);
}

void test_dequeue_is_fifo() {
    joe::Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    CHECK(q.dequeue() == 1);
    CHECK(q.dequeue() == 2);
    CHECK(q.getSize() == 1);
    CHECK(q.dequeue() == 3);
    CHECK(q.isEmpty());
}

void test_dequeue_and_front_on_empty_throw() {
    joe::Queue<int> q;
    CHECK_THROWS(q.dequeue(), std::runtime_error);
    CHECK_THROWS(q.front(), std::runtime_error);
}

void test_interleaved_operations() {
    joe::Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    CHECK(q.dequeue() == 1);
    q.enqueue(3);
    CHECK(q.front() == 2);
    CHECK(q.dequeue() == 2);
    CHECK(q.dequeue() == 3);
    CHECK(q.isEmpty());
}

void test_clear_then_reuse() {
    joe::Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    q.clear();
    CHECK(q.isEmpty());
    q.enqueue(5);
    CHECK(q.front() == 5);
}

void test_copy_is_independent() {
    joe::Queue<int> a;
    a.enqueue(1);
    a.enqueue(2);
    joe::Queue<int> b = a;
    b.dequeue();
    b.enqueue(3);
    CHECK(a.getSize() == 2);
    CHECK(a.front() == 1);
    CHECK(b.front() == 2);
    joe::Queue<int> c;
    c.enqueue(7);
    c = a;
    CHECK(c.getSize() == 2);
    CHECK(c.front() == 1);
}

void test_strings() {
    joe::Queue<std::string> q;
    q.enqueue("x");
    q.enqueue("y");
    CHECK(q.dequeue() == "x");
}

int main() {
    test_new_queue_is_empty();
    test_enqueue_and_front();
    test_dequeue_is_fifo();
    test_dequeue_and_front_on_empty_throw();
    test_interleaved_operations();
    test_clear_then_reuse();
    test_copy_is_independent();
    test_strings();

    std::cout << g_passed << " passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
