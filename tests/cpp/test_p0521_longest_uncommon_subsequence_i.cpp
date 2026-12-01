#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/p0521_longest_uncommon_subsequence_i.cpp"

std::set<std::string> allSubsequences(const std::string& word) {
    std::set<std::string> result;
    const int size = static_cast<int>(word.size());
    for (int mask = 0; mask < (1 << size); ++mask) {
        std::string candidate;
        for (int index = 0; index < size; ++index) {
            if ((mask >> index) & 1) candidate += word[index];
        }
        result.insert(candidate);
    }
    return result;
}

int differenceOracle(const std::set<std::string>& left, const std::set<std::string>& right) {
    int best = -1;
    for (const auto& word : left) {
        if (right.count(word) == 0) best = std::max(best, static_cast<int>(word.size()));
    }
    for (const auto& word : right) {
        if (left.count(word) == 0) best = std::max(best, static_cast<int>(word.size()));
    }
    return best;
}

int main() {
    Solution solution;
    assert(solution.findLUSlength("aba", "cdc") == 3);
    assert(solution.findLUSlength("aaa", "bbb") == 3);
    assert(solution.findLUSlength("aaa", "aaa") == -1);
    assert(solution.findLUSlength("a", "b") == 1);
    assert(solution.findLUSlength("abc", "ab") == 3);
    assert(solution.findLUSlength("a", "aa") == 2);
    assert(solution.findLUSlength("ab", "ba") == 2);
    std::vector<std::string> words;
    std::vector<std::set<std::string>> subsequences;
    for (int length = 1; length <= 6; ++length) {
        for (int mask = 0; mask < (1 << length); ++mask) {
            std::string word(length, 'a');
            for (int index = 0; index < length; ++index) {
                if ((mask >> index) & 1) word[index] = 'b';
            }
            words.push_back(word);
            subsequences.push_back(allSubsequences(word));
        }
    }
    int cases = 0;
    for (std::size_t left = 0; left < words.size(); ++left) {
        for (std::size_t right = 0; right < words.size(); ++right) {
            assert(solution.findLUSlength(words[left], words[right])
                   == differenceOracle(subsequences[left], subsequences[right]));
            ++cases;
        }
    }
    assert(cases == 15876);
    const std::string large(100, 'a');
    assert(solution.findLUSlength(large, large) == -1);
    std::string different = large;
    different.back() = 'z';
    assert(solution.findLUSlength(large, different) == 100);
    assert(solution.findLUSlength(large, std::string(99, 'a')) == 100);
    std::cout << "7 literal, " << cases << " full-subsequence-set and 3 maximum-length cases passed\n";
}
