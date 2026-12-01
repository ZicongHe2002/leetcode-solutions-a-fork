#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0258_add_digits.cpp"

int digitSumOracle(int number) {
    while (number >= 10) {
        int sum = 0;
        for (char digit : std::to_string(number)) sum += digit - '0';
        number = sum;
    }
    return number;
}

int main() {
    Solution solution;
    const auto check = [&](int number, int expected) {
        assert(digitSumOracle(number) == expected);
        assert(solution.addDigits(number) == expected);
    };
    const std::vector<std::pair<int,int>> literals{
        {0,0}, {1,1}, {9,9}, {18,9}, {38,2}, {99,9}, {100,1},
        {999999999,9}, {2147483646,9}, {2147483647,1}
    };
    for (const auto& item : literals) check(item.first,item.second);
    for (int number = 0; number <= 100000; ++number) check(number,digitSumOracle(number));
    long long power = 1;
    for (int exponent = 0; exponent <= 9; ++exponent) {
        check(static_cast<int>(power),1);
        power *= 10;
    }
    std::mt19937 rng(258);
    std::uniform_int_distribution<int> values(0,std::numeric_limits<int>::max());
    for (int trial = 0; trial < 10000; ++trial) {
        const int number = values(rng);
        check(number,digitSumOracle(number));
    }
    std::cout << "10 literals, 100001 consecutive inputs, 10 powers of ten and 10000 seeded inputs passed\n";
}
