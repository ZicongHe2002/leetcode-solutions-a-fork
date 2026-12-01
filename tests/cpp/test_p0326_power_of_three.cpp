#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <set>

#include "../../cpp/p0326_power_of_three.cpp"

int main() {
    Solution solution;
    assert(solution.isPowerOfThree(1));
    assert(!solution.isPowerOfThree(0));
    assert(!solution.isPowerOfThree(-1));
    const int minimum = std::numeric_limits<int>::min();
    const int maximum = std::numeric_limits<int>::max();
    std::set<int> powers;
    for (long long value = 1; value <= maximum; value *= 3)
        powers.insert(static_cast<int>(value));
    assert(powers.size() == 20);
    const auto check = [&](int n) {
        assert(solution.isPowerOfThree(n) == (powers.count(n) != 0));
    };
    for (int n = -100000; n <= 100000; ++n) check(n);
    for (int power : powers) { check(power-1); check(power); check(power+1); }
    check(minimum);
    check(minimum+1);
    check(maximum);
    std::mt19937 rng(326);
    std::uniform_int_distribution<int> values(minimum,maximum);
    for (int trial = 0; trial < 5000; ++trial) check(values(rng));
    std::cout << "3 literals, 200001 dense inputs, all 20 powers and neighbors, 3 extremes and 5000 seeded inputs passed\n";
}
