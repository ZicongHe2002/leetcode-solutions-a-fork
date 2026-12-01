#include <array>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0202_happy_number.cpp"

bool visitedOracle(int number) {
    const std::array<int, 10> squares{0,1,4,9,16,25,36,49,64,81};
    std::set<int> seen;
    while (number != 1 && seen.insert(number).second) {
        int sum = 0;
        for (char digit : std::to_string(number)) sum += squares[digit - '0'];
        number = sum;
    }
    return number == 1;
}

void check(Solution& solution, int number, bool expected) {
    assert(visitedOracle(number) == expected);
    assert(solution.isHappy(number) == expected);
}

int main() {
    Solution solution;
    const std::vector<std::pair<int, bool>> literals{
        {1,true}, {7,true}, {10,true}, {19,true}, {100,true}, {1000000000,true},
        {2,false}, {4,false}, {16,false}, {37,false}, {58,false}, {89,false},
        {145,false}, {42,false}, {20,false}, {2147483647,false}
    };
    for (const auto& item : literals) check(solution, item.first, item.second);
    for (int number = 1; number <= 10000; ++number)
        check(solution, number, visitedOracle(number));
    std::mt19937 rng(202);
    std::uniform_int_distribution<int> values(1, std::numeric_limits<int>::max());
    for (int trial = 0; trial < 2000; ++trial) {
        const int number = values(rng);
        check(solution, number, visitedOracle(number));
    }
    std::cout << "16 literals, 10000 consecutive positives and 2000 seeded inputs passed\n";
}
