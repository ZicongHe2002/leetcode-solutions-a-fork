#include "../../cpp/p0057_insert_interval.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <vector>

using Intervals = std::vector<std::vector<int>>;

// Independent oracle: connected components of the interval-overlap graph.
Intervals graphOracle(Intervals intervals, const std::vector<int>& added) {
    intervals.push_back(added);
    std::vector<std::size_t> parent(intervals.size());
    std::iota(parent.begin(), parent.end(), 0);
    auto root = [&](std::size_t node) {
        while (parent[node] != node) node = parent[node];
        return node;
    };
    for (std::size_t i = 0; i < intervals.size(); ++i) {
        for (std::size_t j = i + 1; j < intervals.size(); ++j) {
            if (std::max(intervals[i][0], intervals[j][0]) <=
                std::min(intervals[i][1], intervals[j][1])) {
                parent[root(i)] = root(j);
            }
        }
    }
    std::map<std::size_t, std::vector<int>> components;
    for (std::size_t i = 0; i < intervals.size(); ++i) {
        const auto representative = root(i);
        auto [entry, inserted] = components.emplace(representative, intervals[i]);
        if (!inserted) {
            entry->second[0] = std::min(entry->second[0], intervals[i][0]);
            entry->second[1] = std::max(entry->second[1], intervals[i][1]);
        }
    }
    Intervals result;
    for (const auto& component : components) result.push_back(component.second);
    std::sort(result.begin(), result.end());
    return result;
}

void check(Solution& solution, Intervals intervals, std::vector<int> added,
           const Intervals& expected) {
    const auto before = intervals;
    const auto addedBefore = added;
    // Sorted output is part of this problem's contract; do not normalize it.
    assert(solution.insert(intervals, added) == expected);
    assert(intervals == before && added == addedBefore);
}

int main() {
    Solution solution;
    check(solution, {}, {4, 4}, {{4, 4}});
    check(solution, {{5, 7}}, {1, 2}, {{1, 2}, {5, 7}});
    check(solution, {{1, 2}}, {5, 7}, {{1, 2}, {5, 7}});
    check(solution, {{1, 9}}, {3, 5}, {{1, 9}});
    check(solution, {{1, 2}, {4, 5}}, {2, 4}, {{1, 5}});
    check(solution, {{0, 0}, {2, 2}}, {1, 1}, {{0, 0}, {1, 1}, {2, 2}});
    check(solution, {{0, 1}, {3, 4}, {7, 8}}, {1, 7}, {{0, 8}});
    check(solution, {}, {100000, 100000}, {{100000, 100000}});

    Intervals alphabet;
    for (int start = 0; start <= 4; ++start) {
        for (int end = start; end <= 4; ++end) alphabet.push_back({start, end});
    }
    int families = 0, queries = 0;
    for (unsigned mask = 0; mask < (1u << alphabet.size()); ++mask) {
        Intervals intervals;
        for (std::size_t i = 0; i < alphabet.size(); ++i) {
            if (mask & (1u << i)) intervals.push_back(alphabet[i]);
        }
        bool disjoint = true;
        for (std::size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i - 1][1] >= intervals[i][0]) disjoint = false;
        }
        if (!disjoint) continue;
        ++families;
        for (const auto& added : alphabet) {
            check(solution, intervals, added, graphOracle(intervals, added));
            ++queries;
        }
    }
    assert(families == 89 && queries == 1335);

    Intervals points;
    for (int i = 0; i < 10000; ++i) points.push_back({2 * i, 2 * i});
    check(solution, points, {0, 100000}, {{0, 100000}});
    auto appended = points;
    appended.push_back({100000, 100000});
    check(solution, points, {100000, 100000}, appended);
    check(solution, points, {1, 19997}, {{0, 0}, {1, 19997}, {19998, 19998}});
    std::cout << "1335 graph-oracle queries over 89 disjoint families, 8 literal and 3 maximum-count cases passed; both inputs unchanged\n";
}
