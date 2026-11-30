#include "../../cpp/p0066_plus_one.cpp"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> decimalDigits(int value) {
    std::vector<int> digits;
    for (char digit : std::to_string(value)) digits.push_back(digit - '0');
    return digits;
}

void check(Solution& solution, std::vector<int> digits, const std::vector<int>& expected) {
    const auto before = digits;
    assert(solution.plusOne(digits) == expected);
    assert(digits == before);
}

int main() {
    Solution solution;
    check(solution, {0}, {1});
    check(solution, {5}, {6});
    check(solution, {9}, {1, 0});
    check(solution, {1, 2, 9}, {1, 3, 0});
    check(solution, {1, 9, 9}, {2, 0, 0});
    check(solution, {9, 0, 9}, {9, 1, 0});
    check(solution, {1, 0, 0}, {1, 0, 1});

    // Independent small-domain expectation: native addition before formatting.
    for (int value = 0; value < 100000; ++value) {
        check(solution, decimalDigits(value), decimalDigits(value + 1));
    }
    std::vector<int> nines(100, 9), expanded(101, 0);
    expanded[0] = 1;
    check(solution, nines, expanded);
    std::vector<int> power(100, 0), afterPower;
    power[0] = 1;
    afterPower = power;
    afterPower.back() = 1;
    check(solution, power, afterPower);
    auto leadingEight = nines;
    leadingEight[0] = 8;
    std::vector<int> carried(100, 0);
    carried[0] = 9;
    check(solution, leadingEight, carried);
    std::vector<int> endingEight(100, 9);
    endingEight.at(99) = 8;
    check(solution, endingEight, nines);
    std::cout << "100000 native-addition oracle values, 7 literal and 4 100-digit cases passed; input unchanged\n";
}
