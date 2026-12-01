#include <array>
#include <cassert>
#include <iostream>

#include "../../cpp/p0509_fibonacci_number.cpp"

int main() {
    const std::array<int, 31> expected{
        0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55,
        89, 144, 233, 377, 610, 987, 1597, 2584, 4181, 6765,
        10946, 17711, 28657, 46368, 75025, 121393, 196418,
        317811, 514229, 832040
    };
    Solution solution;
    for (int n = 0; n <= 30; ++n) assert(solution.fib(n) == expected[n]);
    for (int n = 30; n >= 0; --n) assert(solution.fib(n) == expected[n]);
    for (int n : {30, 0, 1, 2, 30, 0}) assert(solution.fib(n) == expected[n]);
    std::cout << "All 31 legal inputs, reverse order and 6 repeated boundaries passed\n";
}
