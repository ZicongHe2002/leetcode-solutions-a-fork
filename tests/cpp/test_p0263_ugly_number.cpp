#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "../../cpp/p0263_ugly_number.cpp"

int main() {
    const int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    std::set<int> products;
    for (long long two = 1; two <= high; two *= 2)
        for (long long three = two; three <= high; three *= 3)
            for (long long five = three; five <= high; five *= 5)
                products.insert(static_cast<int>(five));
    Solution solution;
    const auto check = [&](int number) {
        assert(solution.isUgly(number) == (products.count(number) != 0));
    };
    const std::vector<std::pair<int,bool>> literals{
        {1,true}, {6,true}, {8,true}, {14,false}, {30,true}, {0,false}, {-1,false},
        {low,false}, {high,false}, {1073741824,true}, {1220703125,true}, {1162261467,true}
    };
    for (const auto& item : literals) {
        assert((products.count(item.first) != 0) == item.second);
        check(item.first);
    }
    int neighborhoods = 0;
    for (int number : products) for (int delta = -1; delta <= 1; ++delta) {
        const long long neighbor = static_cast<long long>(number) + delta;
        if (neighbor <= high) { check(static_cast<int>(neighbor)); ++neighborhoods; }
    }
    for (int number = -10000; number <= 10000; ++number) check(number);
    std::mt19937 rng(263);
    std::uniform_int_distribution<int> values(low,high);
    for (int trial = 0; trial < 10000; ++trial) check(values(rng));
    std::cout << "12 literals, all " << products.size() << " representable products and " << neighborhoods
              << " neighborhood checks, 20001 consecutive integers and 10000 seeded inputs passed\n";
}
