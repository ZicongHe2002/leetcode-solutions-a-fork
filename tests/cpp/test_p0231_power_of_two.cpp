#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "../../cpp/p0231_power_of_two.cpp"

int main() {
    const int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    std::set<int> powers;
    for (long long number = 1; number <= high; number *= 2) powers.insert(static_cast<int>(number));
    Solution solution;
    const auto check = [&](int number) {
        assert(solution.isPowerOfTwo(number) == (powers.count(number) != 0));
    };
    const std::vector<std::pair<int,bool>> literals{
        {low,false}, {-8,false}, {-1,false}, {0,false}, {1,true},
        {2,true}, {3,false}, {16,true}, {high,false}
    };
    for (const auto& item : literals) {
        assert((powers.count(item.first) != 0) == item.second);
        check(item.first);
    }
    assert(powers.size() == 31);
    for (int power : powers) for (int delta = -1; delta <= 1; ++delta) check(power + delta);
    for (int number = -10000; number <= 10000; ++number) check(number);
    std::mt19937 rng(231);
    std::uniform_int_distribution<int> values(low, high);
    for (int trial = 0; trial < 5000; ++trial) check(values(rng));
    std::cout << "9 literals, 93 power-neighbor checks, 20001 consecutive integers and 5000 full-range seeded inputs passed\n";
}
