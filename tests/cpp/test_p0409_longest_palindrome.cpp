#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "../../cpp/p0409_longest_palindrome.cpp"

int search(const std::string& s, int mask, bool centerAvailable,
           std::vector<std::array<int,2>>& memo) {
    if (mask == 0) return 0;
    int& best = memo[mask][centerAvailable];
    if (best != -1) return best;
    int first = 0;
    while ((mask & (1<<first)) == 0) ++first;
    const int rest = mask ^ (1<<first);
    best = search(s,rest,centerAvailable,memo);
    if (centerAvailable) best = std::max(best,1+search(s,rest,false,memo));
    for (int j = first+1; j < static_cast<int>(s.size()); ++j)
        if ((rest & (1<<j)) && s[first] == s[j])
            best = std::max(best,2+search(s,rest^(1<<j),centerAvailable,memo));
    return best;
}

int pairingOracle(const std::string& s) {
    std::vector<std::array<int,2>> memo(1<<s.size(),std::array<int,2>{-1,-1});
    return search(s,(1<<s.size())-1,true,memo);
}

int main() {
    Solution solution;
    const std::vector<std::pair<std::string,int>> cases{
        {"abccccdd",7}, {"a",1}, {"Aa",1}, {"aa",2},
        {"aaBB",4}, {"abc",1}, {"aaabbbb",7}, {"ZZzzZ",5}
    };
    for (const auto& item : cases) assert(solution.longestPalindrome(item.first) == item.second);
    const std::string alphabet = "aAb";
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 8; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            int digits = code;
            std::string s(length,' ');
            for (char& c : s) { c = alphabet[digits%3]; digits /= 3; }
            assert(solution.longestPalindrome(s) == pairingOracle(s));
            ++exhaustive;
        }
    }
    assert(exhaustive == 9840);
    const std::string letters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    assert(solution.longestPalindrome(letters) == 1);
    assert(solution.longestPalindrome(letters+letters) == 104);
    assert(solution.longestPalindrome(std::string(2000,'a')) == 2000);
    assert(solution.longestPalindrome(std::string(1999,'a')+'B') == 1999);
    assert(solution.longestPalindrome(std::string(999,'a')+std::string(1001,'A')) == 1999);
    std::cout << "8 literals, 9840 exhaustive strings with occurrence-pairing oracle and 5 alphabet/size cases passed\n";
}
