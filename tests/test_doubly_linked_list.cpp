// tests of the doubly linked list.
#include <iostream>
#include <stdexcept>
#include <string>
#include "test_utils.h"
#include "../joe/DoublyLinkedList.h"

void test_new_list_isEmpty() {
    joe::DoublyLinkedList<int> list;
    CHECK(list.getSize() == 0);
    CHECK(list.isEmpty());
}

void test_addtoTail_one() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(5);
    CHECK(list.getSize() == 1);
    CHECK(!list.isEmpty());
}

void test_addToTail_three() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.addtoTail(3);
    CHECK(list.getSize() == 3);
}

void test_addtoHead_three() {
    joe::DoublyLinkedList<int> list;
    list.addtoHead(1);
    list.addtoHead(2);
    list.addtoHead(3);
    CHECK(list.getSize() == 3);
}

void test_mixed_adds_size() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoHead(0);
    list.addtoTail(2);
    list.addtoHead(-1);
    CHECK(list.getSize() == 4);
}

void test_remove_on_empty_throws() {
    joe::DoublyLinkedList<int> list;
    CHECK_THROWS(list.removefromTail(), std::runtime_error);
    CHECK_THROWS(list.removefromHead(), std::runtime_error);
}

void test_removefromTail_single() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(7);
    CHECK(list.removefromTail() == 7);
    CHECK(list.getSize() == 0);
    CHECK(list.isEmpty());
}

void test_removefromHead_single() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(7);
    CHECK(list.removefromHead() == 7);
    CHECK(list.isEmpty());
}

void test_removefromTail_order() {    // last in comes out first from the tail
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.addtoTail(3);
    CHECK(list.removefromTail() == 3);
    CHECK(list.getSize() == 2);
    CHECK(list.removefromTail() == 2);
    CHECK(list.removefromTail() == 1);
    CHECK(list.isEmpty());
}

void test_removefromHead_order() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.addtoTail(3);
    CHECK(list.removefromHead() == 1);
    CHECK(list.removefromHead() == 2);
    CHECK(list.removefromHead() == 3);
    CHECK(list.isEmpty());
}

void test_addtoHead_then_removefromTail() {    // checks the links built by adding at the head
    joe::DoublyLinkedList<int> list;
    list.addtoHead(1);
    list.addtoHead(2);
    list.addtoHead(3);    // list is 3,2,1
    CHECK(list.removefromTail() == 1);
    CHECK(list.removefromTail() == 2);
    CHECK(list.removefromTail() == 3);
}

void test_addtoTail_then_removefromHead_mix() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.removefromHead();    // list is 2
    list.addtoTail(3);        // list is 2,3
    CHECK(list.removefromTail() == 3);
    CHECK(list.removefromTail() == 2);
    CHECK(list.isEmpty());
}

void test_front_back() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(10);
    list.addtoTail(20);
    list.addtoTail(30);
    CHECK(list.front() == 10);
    CHECK(list.back() == 30);
}

void test_front_back_on_empty_throw() {
    joe::DoublyLinkedList<int> list;
    CHECK_THROWS(list.front(), std::runtime_error);
    CHECK_THROWS(list.back(), std::runtime_error);
}

void test_elemAt() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(10);
    list.addtoTail(20);
    list.addtoTail(30);
    CHECK(list.elemAt(0) == 10);
    CHECK(list.elemAt(1) == 20);
    CHECK(list.elemAt(2) == 30);
    CHECK_THROWS(list.elemAt(3), std::out_of_range);
}

void test_elemAt_returns_reference() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.elemAt(1) = 99;
    CHECK(list.elemAt(1) == 99);
    CHECK(list.back() == 99);
}

void test_order_after_mixed_adds() {
    joe::DoublyLinkedList<int> list;
    list.addtoHead(1);
    list.addtoTail(2);
    list.addtoHead(0);    // list is 0,1,2
    CHECK(list.elemAt(0) == 0);
    CHECK(list.elemAt(1) == 1);
    CHECK(list.elemAt(2) == 2);
    CHECK(list.front() == 0);
    CHECK(list.back() == 2);
}

void test_clear() {
    joe::DoublyLinkedList<int> list;
    list.addtoTail(1);
    list.addtoTail(2);
    list.addtoTail(3);
    list.clear();
    CHECK(list.getSize() == 0);
    CHECK(list.isEmpty());
    list.addtoTail(5);    // still usable after clear
    CHECK(list.back() == 5);
    CHECK(list.front() == 5);
}

void test_works_with_strings() {    // proves the template works for any data type
    joe::DoublyLinkedList<std::string> list;
    list.addtoTail("a");
    list.addtoTail("b");
    CHECK(list.front() == "a");
    CHECK(list.removefromTail() == "b");
}

void test_copy_constructor_is_independent() {
    joe::DoublyLinkedList<int> a;
    a.addtoTail(1);
    a.addtoTail(2);
    joe::DoublyLinkedList<int> b = a;
    b.addtoTail(3);
    b.elemAt(0) = 100;
    CHECK(a.getSize() == 2);
    CHECK(a.elemAt(0) == 1);    // changing b did not change a
    CHECK(b.getSize() == 3);
    CHECK(b.elemAt(0) == 100);
    CHECK(b.elemAt(1) == 2);
    CHECK(b.back() == 3);
}

void test_copy_of_empty() {
    joe::DoublyLinkedList<int> a;
    joe::DoublyLinkedList<int> b = a;
    CHECK(b.isEmpty());
    b.addtoTail(1);
    CHECK(a.isEmpty());
}

void test_assignment_replaces_old_content() {
    joe::DoublyLinkedList<int> a;
    a.addtoTail(1);
    a.addtoTail(2);
    joe::DoublyLinkedList<int> c;
    c.addtoTail(7);
    c.addtoTail(8);
    c.addtoTail(9);
    c.addtoTail(10);
    c = a;
    CHECK(c.getSize() == 2);
    CHECK(c.elemAt(0) == 1);
    CHECK(c.elemAt(1) == 2);
    c.addtoTail(3);
    CHECK(a.getSize() == 2);    // independent copies
}

void test_self_assignment() {
    joe::DoublyLinkedList<int> a;
    a.addtoTail(1);
    a.addtoTail(2);
    a = a;
    CHECK(a.getSize() == 2);
    CHECK(a.elemAt(0) == 1);
    CHECK(a.elemAt(1) == 2);
}

void test_return_by_value() {    // how the move generator will use it
    auto make = [] {
        joe::DoublyLinkedList<int> l;
        l.addtoTail(4);
        l.addtoTail(5);
        return l;
    };
    joe::DoublyLinkedList<int> got = make();
    CHECK(got.getSize() == 2);
    CHECK(got.back() == 5);
}

int main() {
    test_new_list_isEmpty();
    test_addtoTail_one();
    test_addToTail_three();
    test_addtoHead_three();
    test_mixed_adds_size();
    test_remove_on_empty_throws();
    test_removefromTail_single();
    test_removefromHead_single();
    test_removefromTail_order();
    test_removefromHead_order();
    test_addtoHead_then_removefromTail();
    test_addtoTail_then_removefromHead_mix();
    test_front_back();
    test_front_back_on_empty_throw();
    test_elemAt();
    test_elemAt_returns_reference();
    test_order_after_mixed_adds();
    test_clear();
    test_works_with_strings();
    test_copy_constructor_is_independent();
    test_copy_of_empty();
    test_assignment_replaces_old_content();
    test_self_assignment();
    test_return_by_value();

    std::cout << g_passed << " Passed, " << g_failed << " failed\n";
    return g_failed == 0 ? 0 : 1;
}
