#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>

#include "../../cpp/p0706_design_hashmap.cpp"

void checkTrace(std::uint32_t seed) {
    MyHashMap actual;
    std::map<int, int> expected;
    for (int i = 0; i < 10000; ++i) {
        seed = seed * 1664525u + 1013904223u;
        const int operation = static_cast<int>((seed >> 8) % 3);
        seed = seed * 1664525u + 1013904223u;
        int key = static_cast<int>((seed >> 8) % 64) * 1009;
        if (i % 5 == 0) key = static_cast<int>(seed % 1000001);
        if (i % 7 == 0) key = 0;
        if (i % 11 == 0) key = 1000000;
        seed = seed * 1664525u + 1013904223u;
        const int value = i % 13 == 0 ? 0 : static_cast<int>(seed % 1000001);
        if (operation == 0) {
            actual.put(key, value);
            expected[key] = value;
        } else if (operation == 1) {
            actual.remove(key);
            expected.erase(key);
        } else {
            const auto it = expected.find(key);
            assert(actual.get(key) == (it == expected.end() ? -1 : it->second));
        }
    }
}

int main() {
    MyHashMap first;
    assert(first.get(1) == -1);
    first.put(1, 1);
    first.put(2, 2);
    assert(first.get(1) == 1 && first.get(3) == -1);
    first.put(2, 1);
    assert(first.get(2) == 1);
    first.remove(2);
    first.remove(2);
    assert(first.get(2) == -1);
    for (int i = 0; i < 4; ++i) first.put(i * 1009, i + 10);
    first.put(1009, 0);
    first.remove(0);
    assert(first.get(1009) == 0 && first.get(3027) == 13);
    first.remove(2018);
    assert(first.get(2018) == -1 && first.get(1009) == 0);
    first.remove(3027);
    first.put(2018, 1000000);
    assert(first.get(2018) == 1000000 && first.get(3027) == -1);
    first.put(1000000, 1000000);
    assert(first.get(1000000) == 1000000);
    MyHashMap second;
    assert(second.get(1009) == -1 && second.get(1000000) == -1);
    second.put(1009, 7);
    assert(first.get(1009) == 0 && second.get(1009) == 7);
    for (std::uint32_t seed : {1u, 42u, 20261201u, 0xffffffffu}) checkTrace(seed);
    MyHashMap cycles;
    for (int i = 0; i < 1250; ++i) {
        const int key = i % 64 * 1009;
        cycles.put(key, i);
        assert(cycles.get(key) == i);
        cycles.put(key, 0);
        assert(cycles.get(key) == 0);
        cycles.remove(key);
        assert(cycles.get(key) == -1);
        cycles.remove(key);
        assert(cycles.get(key) == -1);
    }
    std::cout << "literal collision/update/boundary/isolation trace, 4 map-oracle traces and 1 cycle trace of 10000 calls each passed\n";
}
