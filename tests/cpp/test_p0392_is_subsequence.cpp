#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <tuple>
#include <vector>

#include "../../cpp/p0392_is_subsequence.cpp"

bool lcsOracle(const std::string& s, const std::string& t) {
    std::vector<std::vector<int>> dp(s.size()+1,std::vector<int>(t.size()+1,0));
    for (std::size_t i = 1; i <= s.size(); ++i)
        for (std::size_t j = 1; j <= t.size(); ++j)
            dp[i][j] = s[i-1] == t[j-1] ? dp[i-1][j-1]+1 : std::max(dp[i-1][j],dp[i][j-1]);
    return dp.back().back() == static_cast<int>(s.size());
}

void check(const std::string& s, const std::string& t) {
    Solution solution;
    assert(solution.isSubsequence(s,t) == lcsOracle(s,t));
}

std::vector<std::string> binaryStrings(int maximumLength) {
    std::vector<std::string> result{std::string()};
    for (int length = 1; length <= maximumLength; ++length) {
        for (int mask = 0; mask < (1<<length); ++mask) {
            std::string s(length,'a');
            for (int i = 0; i < length; ++i) if (mask & (1<<i)) s[i] = 'b';
            result.push_back(s);
        }
    }
    return result;
}

int main() {
    Solution solution;
    const std::vector<std::tuple<std::string,std::string,bool>> cases{
        {"","",true}, {"","abc",true}, {"a","",false},
        {"abc","ahbgdc",true}, {"axc","ahbgdc",false},
        {"aa","a",false}, {"aa","baa",true}, {"ba","ab",false},
        {"abc","abc",true}, {"abc","acb",false}
    };
    for (const auto& item : cases)
        assert(solution.isSubsequence(std::get<0>(item),std::get<1>(item)) == std::get<2>(item));
    const auto sources = binaryStrings(5), targets = binaryStrings(7);
    assert(sources.size()*targets.size() == 16065);
    for (const auto& s : sources) for (const auto& t : targets) check(s,t);
    std::mt19937 rng(392);
    std::uniform_int_distribution<int> sourceLength(0,20), targetLength(0,50), letter(0,2);
    for (int trial = 0; trial < 5000; ++trial) {
        std::string s(sourceLength(rng),'a'), t(targetLength(rng),'a');
        for (char& c : s) c = static_cast<char>('a'+letter(rng));
        for (char& c : t) c = static_cast<char>('a'+letter(rng));
        check(s,t);
    }
    check(std::string(100,'a'),std::string(10000,'a'));
    check(std::string(100,'b'),std::string(10000,'a'));
    check(std::string(99,'a')+'b',std::string(9999,'a')+'b');
    std::cout << "10 literals, 16065 exhaustive string pairs, 5000 seeded cases and 3 maximum-size cases passed\n";
}
