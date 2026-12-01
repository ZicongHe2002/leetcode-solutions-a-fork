#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/p0097_interleaving_string.cpp"

std::vector<std::string> binaryStrings(int length) {
    std::vector<std::string> result;
    for (int mask = 0; mask < (1 << length); ++mask) {
        std::string s(length, 'a');
        for (int i = 0; i < length; ++i) if (mask & (1 << i)) s[i] = 'b';
        result.push_back(s);
    }
    return result;
}

std::set<std::string> allInterleavings(const std::string& a, const std::string& b) {
    // Assign every output position to a source; no DP recurrence is used.
    const int total = static_cast<int>(a.size() + b.size());
    std::set<std::string> result;
    for (int mask = 0; mask < (1 << total); ++mask) {
        int selected = 0;
        for (int bit = 0; bit < total; ++bit) if (mask & (1 << bit)) ++selected;
        if (selected != static_cast<int>(a.size())) continue;
        std::size_t i = 0, j = 0;
        std::string candidate;
        for (int bit = 0; bit < total; ++bit)
            candidate += (mask & (1 << bit)) ? a[i++] : b[j++];
        result.insert(candidate);
    }
    return result;
}

int main() {
    Solution solution;
    assert(solution.isInterleave("", "", ""));
    assert(solution.isInterleave("", "abc", "abc"));
    assert(solution.isInterleave("abc", "", "abc"));
    assert(!solution.isInterleave("", "abc", "acb"));
    assert(!solution.isInterleave("a", "b", "a"));
    assert(!solution.isInterleave("a", "b", "aba"));
    assert(solution.isInterleave("ab", "ac", "acab")); // Choosing source 1 greedily fails.
    assert(!solution.isInterleave("ab", "cd", "adbc")); // Same counts, wrong source order.
    assert(solution.isInterleave("aabcc", "dbbca", "aadbbcbcac"));
    assert(!solution.isInterleave("aabcc", "dbbca", "aadbbbaccc"));
    assert(solution.isInterleave("aa", "aa", "aaaa"));
    int targets = 0, mismatches = 0;
    for (int m = 0; m <= 4; ++m) {
        for (int n = 0; n <= 4; ++n) {
            const auto candidates = binaryStrings(m + n);
            for (const auto& a : binaryStrings(m)) {
                for (const auto& b : binaryStrings(n)) {
                    const auto possible = allInterleavings(a, b);
                    for (const auto& target : candidates) {
                        assert(solution.isInterleave(a, b, target) == (possible.count(target) != 0));
                        ++targets;
                    }
                    assert(!solution.isInterleave(a, b, a + b + 'a'));
                    ++mismatches;
                }
            }
        }
    }
    assert(targets == 116281 && mismatches == 961);
    const std::string a(100, 'a'), b(100, 'b');
    assert(solution.isInterleave(a, b, a + b));
    assert(solution.isInterleave(a, b, b + a));
    std::string alternating;
    for (int i = 0; i < 100; ++i) alternating += "ab";
    assert(solution.isInterleave(a, b, alternating));
    alternating.back() = 'c';
    assert(!solution.isInterleave(a, b, alternating));
    assert(solution.isInterleave(a, a, std::string(200, 'a')));
    assert(!solution.isInterleave(std::string(99, 'a') + 'b', std::string(99, 'b') + 'a', a + b));
    std::cout << "116281 exhaustive targets, 961 length mismatches, 11 literals and 6 maximum-length cases passed\n";
}
