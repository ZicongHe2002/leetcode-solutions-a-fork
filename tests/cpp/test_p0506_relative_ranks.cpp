#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "../../cpp/p0506_relative_ranks.cpp"

std::vector<std::string> countingOracle(const std::vector<int>& scores) {
    std::vector<std::string> result;
    for (int value : scores) {
        int place = 1;
        for (int other : scores) place += other > value;
        if (place == 1) result.push_back("Gold Medal");
        else if (place == 2) result.push_back("Silver Medal");
        else if (place == 3) result.push_back("Bronze Medal");
        else result.push_back(std::to_string(place));
    }
    return result;
}

int main() {
    Solution solution;
    const auto expect = [&](std::vector<int> scores, const std::vector<std::string>& expected) {
        const auto original = scores;
        assert(solution.findRelativeRanks(scores) == expected);
        assert(scores == original);
    };
    expect({5, 4, 3, 2, 1}, {"Gold Medal", "Silver Medal", "Bronze Medal", "4", "5"});
    expect({10, 3, 8, 9, 4}, {"Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"});
    expect({0}, {"Gold Medal"});
    expect({0, 1000000}, {"Silver Medal", "Gold Medal"});
    expect({2, 0, 1}, {"Gold Medal", "Bronze Medal", "Silver Medal"});
    expect({0, 1, 2, 3}, {"4", "Bronze Medal", "Silver Medal", "Gold Medal"});
    int cases = 0;
    for (int length = 1; length <= 8; ++length) {
        std::vector<int> values(length);
        for (int index = 0; index < length; ++index) values[index] = 17 + index * 101;
        do {
            expect(values, countingOracle(values));
            ++cases;
        } while (std::next_permutation(values.begin(), values.end()));
    }
    assert(cases == 46233);
    std::vector<int> large(10000);
    for (int index = 0; index < 10000; ++index) large[index] = index * 100;
    expect(large, countingOracle(large));
    std::reverse(large.begin(), large.end());
    expect(large, countingOracle(large));
    std::mt19937 random(506);
    std::shuffle(large.begin(), large.end(), random);
    expect(large, countingOracle(large));
    std::cout << "6 literal, " << cases << " permutation and 3 maximum-size cases passed\n";
}
