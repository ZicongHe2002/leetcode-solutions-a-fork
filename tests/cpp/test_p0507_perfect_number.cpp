#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0507_perfect_number.cpp"

bool directDivisorsOracle(int value) {
    long long sum = 0;
    for (int divisor = 1; divisor <= value / 2; ++divisor) {
        if (value % divisor == 0) sum += divisor;
    }
    return sum == value;
}

int main() {
    Solution solution;
    assert(solution.checkPerfectNumber(28));
    assert(solution.checkPerfectNumber(6));
    assert(solution.checkPerfectNumber(496));
    assert(solution.checkPerfectNumber(8128));
    assert(solution.checkPerfectNumber(33550336));
    assert(!solution.checkPerfectNumber(1));
    assert(!solution.checkPerfectNumber(2));
    assert(!solution.checkPerfectNumber(12));
    assert(!solution.checkPerfectNumber(36));
    assert(!solution.checkPerfectNumber(49));
    assert(!solution.checkPerfectNumber(100000000));

    constexpr int limit = 100000;
    std::vector<long long> sums(limit + 1, 0);
    for (int divisor = 1; divisor <= limit / 2; ++divisor) {
        for (int multiple = 2 * divisor; multiple <= limit; multiple += divisor) {
            sums[multiple] += divisor;
        }
    }
    for (int value = 1; value <= limit; ++value) {
        assert(solution.checkPerfectNumber(value) == (sums[value] == value));
    }
    for (int value : {33550336, 99999989, 100000000}) {
        assert(solution.checkPerfectNumber(value) == directDivisorsOracle(value));
    }
    std::cout << "11 literal, 100000 divisor-sieve and 3 large direct-oracle cases passed\n";
}
