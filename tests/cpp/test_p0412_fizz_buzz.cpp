#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0412_fizz_buzz.cpp"

std::vector<std::string> multiplesOracle(int n) {
    std::vector<std::string> result;
    for (int value = 1; value <= n; ++value) result.push_back(std::to_string(value));
    for (int value = 3; value <= n; value += 3) result[value - 1] = "Fizz";
    for (int value = 5; value <= n; value += 5) result[value - 1] = "Buzz";
    for (int value = 15; value <= n; value += 15) result[value - 1] = "FizzBuzz";
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](int n, const std::vector<std::string>& expected) {
        assert(solution.fizzBuzz(n) == expected);
    };
    expect(1, {"1"});
    expect(3, {"1", "2", "Fizz"});
    expect(5, {"1", "2", "Fizz", "4", "Buzz"});
    expect(15, {"1", "2", "Fizz", "4", "Buzz", "Fizz", "7", "8", "Fizz",
                "Buzz", "11", "Fizz", "13", "14", "FizzBuzz"});
    for (int n = 1; n <= 100; ++n) expect(n, multiplesOracle(n));
    expect(10000, multiplesOracle(10000));
    std::cout << "4 literal vectors, 100 small complete outputs and maximum n=10000 passed\n";
}
