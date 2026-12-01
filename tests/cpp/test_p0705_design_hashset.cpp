#include <cassert>
#include <cstdint>
#include <iostream>
#include <set>

#include "../../cpp/p0705_design_hashset.cpp"

void checkTrace(std::uint32_t seed) {
    MyHashSet actual;
    std::set<int> expected;
    for (int i = 0; i < 10000; ++i) {
        seed = seed * 1664525u + 1013904223u;
        const int operation = static_cast<int>(seed % 3);
        seed = seed * 1664525u + 1013904223u;
        int key = static_cast<int>((seed >> 8) % 64) * 7919;
        if (i % 7 == 0) key = 0;
        if (i % 11 == 0) key = 1000000;
        if (i % 13 == 0) key = 999999;
        if (operation == 0) {
            actual.add(key);
            expected.insert(key);
        } else if (operation == 1) {
            actual.remove(key);
            expected.erase(key);
        } else {
            assert(actual.contains(key) == (expected.count(key) != 0));
        }
    }
}

int main() {
    MyHashSet first;
    assert(!first.contains(1));
    first.add(1);
    first.add(2);
    assert(first.contains(1));
    assert(!first.contains(3));
    first.add(2);
    assert(first.contains(2));
    first.remove(2);
    assert(!first.contains(2));
    first.remove(2);
    first.add(0);
    first.add(1000000);
    assert(first.contains(0) && first.contains(1000000));
    first.remove(0);
    assert(!first.contains(0) && first.contains(1000000));
    MyHashSet second;
    assert(!second.contains(1) && !second.contains(1000000));
    second.add(2);
    assert(second.contains(2) && !first.contains(2));
    for (std::uint32_t seed : {1u, 42u, 20261201u, 0xffffffffu}) checkTrace(seed);
    MyHashSet cycles;
    for (int i = 0; i < 2500; ++i) {
        const int key = i * 400;
        cycles.add(key);
        assert(cycles.contains(key));
        cycles.remove(key);
        assert(!cycles.contains(key));
    }
    std::cout << "literal boundary/idempotence/independence trace, 4 set-oracle traces and 1 cycle trace of 10000 calls each passed\n";
}
