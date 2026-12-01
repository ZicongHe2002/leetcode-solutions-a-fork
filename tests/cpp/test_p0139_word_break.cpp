#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

#include "../../cpp/p0139_word_break.cpp"

bool cutOracle(const std::string& s, const std::vector<std::string>& words) {
    const int n = static_cast<int>(s.size());
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int begin = 0;
        bool valid = true;
        for (int end = 1; end <= n; ++end) {
            if (end == n || (mask & (1 << (end - 1)))) {
                const auto piece = s.substr(begin, end - begin);
                if (std::find(words.begin(), words.end(), piece) == words.end()) {
                    valid = false; break;
                }
                begin = end;
            }
        }
        if (valid) return true;
    }
    return false;
}

void check(Solution& solution, std::string s, std::vector<std::string> words, bool expected) {
    const auto originalString = s;
    const auto originalWords = words;
    assert(solution.wordBreak(s, words) == expected);
    assert(s == originalString && words == originalWords);
}

int main() {
    Solution solution;
    check(solution, "leetcode", {"leet","code"}, true);
    check(solution, "applepenapple", {"apple","pen"}, true);
    check(solution, "catsandog", {"cats","dog","sand","and","cat"}, false);
    check(solution, "cars", {"car","ca","rs"}, true);
    check(solution, "a", {"aa"}, false);
    check(solution, "aaaaaaa", {"aaaa","aaa"}, true);
    check(solution, "ab", {"a","b"}, true);
    check(solution, "a", {"a"}, true);
    check(solution, "aaaa", {"aa"}, true);

    const std::vector<std::string> universe{"a","b","aa","ab","ba","bb"};
    int cases = 0;
    for (int n = 1; n <= 8; ++n) {
        for (int bits = 0; bits < (1 << n); ++bits) {
            std::string s(n, 'a');
            for (int i = 0; i < n; ++i) if (bits & (1 << i)) s[i] = 'b';
            for (int mask = 1; mask < 64; ++mask) {
                std::vector<std::string> words;
                for (int i = 0; i < 6; ++i) if (mask & (1 << i)) words.push_back(universe[i]);
                check(solution, s, words, cutOracle(s, words));
                ++cases;
            }
        }
    }
    assert(cases == 32130);
    check(solution, std::string(300, 'a'), {"a"}, true);
    std::vector<std::string> prefixes;
    for (int n = 1; n <= 20; ++n) prefixes.emplace_back(n, 'a');
    check(solution, std::string(299, 'a') + 'b', prefixes, false);
    std::vector<std::string> thousand;
    for (char a = 'a'; a <= 'j'; ++a)
        for (char b = 'a'; b <= 'j'; ++b)
            for (char c = 'a'; c <= 'j'; ++c) thousand.push_back(std::string{a,b,c});
    assert(thousand.size() == 1000);
    check(solution, std::string(300, 'a'), thousand, true);
    check(solution, std::string(299, 'a') + 'z', thousand, false);
    std::cout << "32130 exhaustive string/dictionary pairs, 9 literals and 4 length-300 cases passed; inputs unchanged\n";
}
