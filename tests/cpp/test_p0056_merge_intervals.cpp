#include "../../cpp/p0056_merge_intervals.cpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <vector>

using Intervals = std::vector<std::vector<int>>;

// Independent small-domain oracle. Half steps preserve gaps between integers.
Intervals coverageOracle(const Intervals& intervals) {
    std::array<bool, 9> covered{};
    for (const auto& interval : intervals) {
        for (int position = 2 * interval[0]; position <= 2 * interval[1]; ++position) {
            covered[position] = true;
        }
    }
    Intervals result;
    for (int position = 0; position < 9;) {
        if (!covered[position]) {
            ++position;
            continue;
        }
        const int start = position;
        while (position + 1 < 9 && covered[position + 1]) ++position;
        assert(start % 2 == 0 && position % 2 == 0);
        result.push_back({start / 2, position / 2});
        ++position;
    }
    return result;
}

void check(Solution& solution, Intervals intervals, Intervals expected) {
    const auto before = intervals;
    auto actual = solution.merge(intervals);
    assert(intervals == before);
    std::sort(actual.begin(), actual.end());
    std::sort(expected.begin(), expected.end());
    assert(actual == expected);
}

int main() {
    Solution solution;
    check(solution, {{3, 3}}, {{3, 3}});
    check(solution, {{6, 8}, {2, 6}}, {{2, 8}});
    check(solution, {{1, 9}, {3, 5}, {2, 7}}, {{1, 9}});
    check(solution, {{0, 0}, {1, 1}}, {{0, 0}, {1, 1}});
    check(solution, {{0, 2}, {6, 7}, {2, 6}}, {{0, 7}});
    check(solution, {{9, 10}, {1, 2}, {5, 5}}, {{1, 2}, {5, 5}, {9, 10}});
    check(solution, {{4, 4}, {4, 4}}, {{4, 4}});
    check(solution, {{10000, 10000}, {0, 10000}}, {{0, 10000}});

    Intervals alphabet;
    for (int start = 0; start <= 4; ++start) {
        for (int end = start; end <= 4; ++end) alphabet.push_back({start, end});
    }
    assert(alphabet.size() == 15);
    int cases = 0, combinations = 1;
    for (int n = 1; n <= 4; ++n) {
        combinations *= 15;
        for (int code = 0; code < combinations; ++code) {
            Intervals intervals;
            int digits = code;
            for (int i = 0; i < n; ++i) {
                intervals.push_back(alphabet[digits % 15]);
                digits /= 15;
            }
            check(solution, intervals, coverageOracle(intervals));
            ++cases;
        }
    }
    assert(cases == 54240);

    Intervals points, chain;
    for (int i = 0; i < 10000; ++i) {
        points.push_back({i, i});
        chain.push_back({i, i + 1});
    }
    const auto sortedPoints = points;
    std::reverse(points.begin(), points.end());
    std::reverse(chain.begin(), chain.end());
    check(solution, points, sortedPoints);
    check(solution, chain, {{0, 10000}});
    check(solution, Intervals(10000, {0, 10000}), {{0, 10000}});
    std::cout << "54240 half-step coverage-oracle lists, 8 literal and 3 maximum-count cases passed; input unchanged\n";
}
