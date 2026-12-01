#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0599_minimum_index_sum_of_two_lists.cpp"

using Names = std::vector<std::string>;

Names matchingPairsOracle(const Names& first, const Names& second) {
    std::vector<std::pair<int, std::string>> matches;
    for (int i = 0; i < static_cast<int>(first.size()); ++i) {
        for (int j = 0; j < static_cast<int>(second.size()); ++j) {
            if (first[i] == second[j]) matches.emplace_back(i + j, first[i]);
        }
    }
    std::sort(matches.begin(), matches.end());
    Names result;
    for (const auto& match : matches) {
        if (match.first != matches.front().first) break;
        result.push_back(match.second);
    }
    return result;
}

void generateLists(Names& current, int used, std::vector<Names>& lists) {
    if (!current.empty()) lists.push_back(current);
    for (int i = 0; i < 4; ++i) {
        if (used & (1 << i)) continue;
        current.emplace_back(1, static_cast<char>('A' + i));
        generateLists(current, used | (1 << i), lists);
        current.pop_back();
    }
}

std::string longName(char prefix, int number) {
    std::string name(27, prefix);
    for (int i = 0; i < 3; ++i) {
        name += static_cast<char>('a' + number % 26);
        number /= 26;
    }
    return name;
}

int main() {
    Solution solution;
    const auto expect = [&](Names first, Names second, Names expected) {
        const auto originalFirst = first;
        const auto originalSecond = second;
        auto actual = solution.findRestaurant(first, second);
        std::sort(actual.begin(), actual.end());
        std::sort(expected.begin(), expected.end());
        assert(actual == expected);
        assert(first == originalFirst && second == originalSecond);
    };
    expect({"Shogun", "Tapioca Express", "Burger King", "KFC"}, {"Piatti", "Shogun"}, {"Shogun"});
    expect({"A", "B", "C", "D"}, {"D", "C", "A"}, {"A"});
    expect({"happy", "sad", "good"}, {"sad", "happy", "good"}, {"happy", "sad"});
    expect({"A", "B", "C"}, {"C", "B", "A"}, {"A", "B", "C"});
    expect({"One"}, {"One"}, {"One"});
    expect({"Cafe", "cafe"}, {"cafe"}, {"cafe"});
    expect({"A B", "AB"}, {"AB"}, {"AB"});
    Names current;
    std::vector<Names> lists;
    generateLists(current, 0, lists);
    assert(lists.size() == 64);
    int cases = 0;
    for (const auto& first : lists) {
        for (const auto& second : lists) {
            const auto expected = matchingPairsOracle(first, second);
            if (expected.empty()) continue;
            expect(first, second, expected);
            ++cases;
        }
    }
    assert(cases == 3964);
    Names first, second;
    for (int i = 0; i < 1000; ++i) first.push_back(longName('A', i));
    second = first;
    std::reverse(second.begin(), second.end());
    expect(first, second, first);
    expect(first, first, {first.front()});
    second.clear();
    for (int i = 0; i < 999; ++i) second.push_back(longName('B', i));
    second.push_back(first.back());
    expect(first, second, {first.back()});
    std::cout << "7 literal, " << cases << " list-pair oracle and 3 maximum-size cases passed\n";
}
