#include "../../cpp/p0080_remove_duplicates_ii.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <vector>

std::vector<int> frequencyOracle(const std::vector<int>& values) {
    std::map<int, int> counts;
    for (int value : values) ++counts[value];
    std::vector<int> expected;
    for (const auto& entry : counts) {
        expected.insert(expected.end(), std::min(entry.second, 2), entry.first);
    }
    return expected;
}

void checkExpected(Solution& solution, std::vector<int> values,
                   const std::vector<int>& expected) {
    assert(std::is_sorted(values.begin(), values.end()));
    const auto size = values.size(), capacity = values.capacity();
    const auto* allocation = values.data();
    const int count = solution.removeDuplicates(values);
    assert(count >= 0 && static_cast<std::size_t>(count) == expected.size());
    assert(values.size() == size && values.capacity() == capacity);
    assert(values.data() == allocation);
    assert(std::equal(expected.begin(), expected.end(), values.begin()));
    // The contract intentionally leaves the tail after count unspecified.
}

void check(Solution& solution, const std::vector<int>& values) {
    checkExpected(solution, values, frequencyOracle(values));
}

int main() {
    Solution solution;
    checkExpected(solution, {0}, {0});
    checkExpected(solution, {1, 1}, {1, 1});
    checkExpected(solution, {1, 1, 1}, {1, 1});
    checkExpected(solution, {-2, 0, 3}, {-2, 0, 3});
    checkExpected(solution, {-1, -1, -1, 0, 0, 2, 2, 2}, {-1, -1, 0, 0, 2, 2});
    checkExpected(solution, {-10000, -10000, -10000, 10000, 10000, 10000},
                  {-10000, -10000, 10000, 10000});
    checkExpected(solution, {-3, -3, 0, 0, 0, 4}, {-3, -3, 0, 0, 4});
    const int alphabet[] = {-10000, -1, 0, 1, 10000};
    int cases = 0;
    for (int code = 1; code < 7776; ++code) {
        int encoded = code;
        std::vector<int> values;
        for (int value : alphabet) {
            values.insert(values.end(), encoded % 6, value);
            encoded /= 6;
        }
        check(solution, values);
        ++cases;
    }
    assert(cases == 7775);
    check(solution, std::vector<int>(30000, 7));
    std::vector<int> extremes(15000, -10000), doubled, tripled;
    extremes.insert(extremes.end(), 15000, 10000);
    for (int value = -7500; value < 7500; ++value) doubled.insert(doubled.end(), 2, value);
    for (int value = -5000; value < 5000; ++value) tripled.insert(tripled.end(), 3, value);
    check(solution, extremes);
    check(solution, doubled);
    check(solution, tripled);
    std::cout << "7775 frequency configurations, 7 literals and 4 length-30000 cases passed; prefix and in-place storage verified\n";
}
