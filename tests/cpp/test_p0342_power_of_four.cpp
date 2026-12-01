#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "../../cpp/p0342_power_of_four.cpp"

int main() {
    Solution solution;
    const std::vector<std::pair<int,bool>> cases{
        {1,true}, {4,true}, {16,true}, {7,false}, {8,false}, {0,false}, {-4,false}
    };
    for (const auto& item : cases) assert(solution.isPowerOfFour(item.first) == item.second);
    const int minimum = std::numeric_limits<int>::min();
    const int maximum = std::numeric_limits<int>::max();
    std::set<int> powers;
    for (long long value = 1; value <= maximum; value *= 4)
        powers.insert(static_cast<int>(value));
    assert(powers.size() == 16);
    const auto check = [&](int n) {
        assert(solution.isPowerOfFour(n) == (powers.count(n) != 0));
    };
    for (int n = -100000; n <= 100000; ++n) check(n);
    for (int power : powers) { check(power-1); check(power); check(power+1); }
    for (long long power = 1; power <= maximum; power *= 2) check(static_cast<int>(power));
    check(minimum);
    check(minimum+1);
    check(maximum);
    std::mt19937 rng(342);
    std::uniform_int_distribution<int> values(minimum,maximum);
    for (int trial = 0; trial < 5000; ++trial) check(values(rng));
    std::cout << "7 literals, 200001 dense inputs, 16 powers of four and neighbors, 31 powers of two, 3 extremes and 5000 seeded inputs passed\n";
}
