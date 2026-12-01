#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

int activeN = 1;
int firstBad = 1;
int calls = 0;

bool isBadVersion(int version) {
    assert(version >= 1 && version <= activeN);
    ++calls;
    return version >= firstBad;
}

#include "../../cpp/p0278_first_bad_version.cpp"

void check(int n, int bad) {
    assert(1 <= bad && bad <= n);
    activeN = n;
    firstBad = bad;
    calls = 0;
    Solution solution;
    assert(solution.firstBadVersion(n) == bad);
    int bound = 0;
    for (long long power = 1; power < n; power *= 2) ++bound;
    assert(calls <= bound);
}

int main() {
    int exhaustive = 0;
    for (int n = 1; n <= 256; ++n) for (int bad = 1; bad <= n; ++bad) {
        check(n,bad);
        ++exhaustive;
    }
    assert(exhaustive == 32896);
    const int maximum = std::numeric_limits<int>::max();
    const std::vector<std::pair<int,int>> boundaries{
        {maximum,1}, {maximum,2}, {maximum,maximum/2},
        {maximum,maximum-1}, {maximum,maximum}, {1073741824,1073741824}
    };
    for (const auto& item : boundaries) check(item.first,item.second);
    std::mt19937 rng(278);
    std::uniform_int_distribution<int> lengths(1,maximum);
    for (int trial = 0; trial < 5000; ++trial) {
        const int n = lengths(rng);
        std::uniform_int_distribution<int> thresholds(1,n);
        check(n,thresholds(rng));
    }
    std::cout << "32896 exhaustive thresholds, 6 large boundaries and 5000 seeded cases passed; query range and logarithmic call bound checked\n";
}
