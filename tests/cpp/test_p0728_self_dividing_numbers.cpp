#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0728_self_dividing_numbers.cpp"

std::vector<int> reference(int left, int right) {
    std::vector<int> result;
    for (int value = left; value <= right; ++value) {
        bool valid = true;
        for (char c : std::to_string(value)) {
            if (c == '0' || value % (c - '0') != 0) valid = false;
        }
        if (valid) result.push_back(value);
    }
    return result;
}

void check(int left, int right, const std::vector<int>& expected) {
    Solution solution;
    assert(solution.selfDividingNumbers(left, right) == expected);
}

int main() {
    check(1, 22, {1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 15, 22});
    check(47, 85, {48, 55, 66, 77});
    check(10, 10, {});
    check(128, 128, {128});
    check(26, 26, {});
    check(10000, 10000, {});
    check(99, 101, {99});
    check(101, 111, {111});
    check(100, 100, {});
    for (int value = 1; value <= 10000; ++value) {
        check(value, value, reference(value, value));
    }
    int intervals = 0;
    for (int left = 1; left <= 100; ++left) {
        for (int right = left; right <= 100; ++right) {
            check(left, right, reference(left, right));
            ++intervals;
        }
    }
    assert(intervals == 5050);
    check(1, 10000, reference(1, 10000));
    std::cout << "9 literals, all 10000 singleton inputs, 5050 short intervals and the full legal interval passed\n";
}
