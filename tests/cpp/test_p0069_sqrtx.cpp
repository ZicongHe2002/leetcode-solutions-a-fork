#include "../../cpp/p0069_sqrtx.cpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>

// The mathematical interval uniquely determines floor(sqrt(x)).
// Products are deliberately 64-bit; the implementation uses division instead.
void check(Solution& solution, int x) {
    const int actual = solution.mySqrt(x);
    assert(actual >= 0);
    const long long root = actual;
    assert(root * root <= x);
    assert((root + 1) * (root + 1) > x);
}

int main() {
    Solution solution;
    assert(solution.mySqrt(0) == 0);
    assert(solution.mySqrt(1) == 1);
    assert(solution.mySqrt(2) == 1);
    assert(solution.mySqrt(3) == 1);
    assert(solution.mySqrt(4) == 2);
    assert(solution.mySqrt(8) == 2);
    assert(solution.mySqrt(9) == 3);
    assert(solution.mySqrt(10) == 3);
    assert(solution.mySqrt(INT_MAX) == 46340);
    for (int x = 0; x <= 100000; ++x) check(solution, x);
    int boundaries = 0;
    for (long long root = 0; root <= 46340; ++root) {
        for (int delta = -1; delta <= 1; ++delta) {
            const long long x = root * root + delta;
            if (x < 0 || x > INT_MAX) continue;
            check(solution, static_cast<int>(x));
            ++boundaries;
        }
    }
    assert(boundaries == 139022);
    std::mt19937 generator(69);
    for (int i = 0; i < 10000; ++i) {
        check(solution, static_cast<int>(generator() & 0x7fffffffU));
    }
    std::cout << "100001 consecutive inputs, 139022 square boundaries, 10000 seeded values and 9 literals passed\n";
}
