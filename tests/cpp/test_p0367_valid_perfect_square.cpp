#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

#include "../../cpp/p0367_valid_perfect_square.cpp"

int main() {
    Solution solution;
    const std::vector<std::pair<int,bool>> cases{
        {1,true}, {2,false}, {4,true}, {14,false}, {16,true},
        {2147395600,true}, {2147395601,false}, {2147483647,false}
    };
    for (const auto& item : cases) assert(solution.isPerfectSquare(item.first) == item.second);
    const int maximum = std::numeric_limits<int>::max();
    std::vector<int> squares;
    for (long long root = 1; root*root <= maximum; ++root)
        squares.push_back(static_cast<int>(root*root));
    assert(squares.size() == 46340);
    const auto check = [&](int n) {
        const bool expected = std::binary_search(squares.begin(),squares.end(),n);
        assert(solution.isPerfectSquare(n) == expected);
    };
    for (int n = 1; n <= 100000; ++n) check(n);
    for (int square : squares) {
        if (square > 1) check(square-1);
        check(square);
        check(square+1);
    }
    std::mt19937 rng(367);
    std::uniform_int_distribution<int> values(1,maximum);
    for (int trial = 0; trial < 5000; ++trial) check(values(rng));
    std::cout << "8 literals, 100000 dense integers, all 46340 positive int squares and valid neighbors, and 5000 seeded inputs passed\n";
}
