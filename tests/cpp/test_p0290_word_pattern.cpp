#include <cassert>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>

#include "../../cpp/p0290_word_pattern.cpp"

std::string join(const std::vector<std::string>& words) {
    std::string text;
    for (const auto& word : words) {
        if (!text.empty()) text += ' ';
        text += word;
    }
    return text;
}

// A bijection preserves and reflects equality for every pair of positions.
bool pairwiseOracle(const std::string& pattern, const std::vector<std::string>& words) {
    if (pattern.size() != words.size()) return false;
    for (std::size_t i = 0; i < pattern.size(); ++i)
        for (std::size_t j = 0; j < i; ++j)
            if ((pattern[i] == pattern[j]) != (words[i] == words[j])) return false;
    return true;
}

int main() {
    Solution solution;
    const std::vector<std::tuple<std::string,std::string,bool>> cases{
        {"abba","dog cat cat dog",true}, {"abba","dog cat cat fish",false},
        {"aaaa","dog cat cat dog",false}, {"ab","dog dog",false},
        {"aa","dog cat",false}, {"a","dog",true},
        {"a","dog cat",false}, {"ab","dog",false},
        {"abc","a aa aaa",true}, {"abca","a aa aaa a",true},
        {"abca","a aa aaa aa",false}, {"aaa","a a a",true}
    };
    for (const auto& item : cases)
        assert(solution.wordPattern(std::get<0>(item),std::get<1>(item)) == std::get<2>(item));
    const std::vector<std::string> alphabet{"a","b","aa"};
    int exhaustive = 0;
    int combinations = 1;
    for (int length = 1; length <= 5; ++length) {
        combinations *= 3;
        for (int p = 0; p < combinations; ++p) {
            std::string pattern(length,'a');
            int code = p;
            for (char& c : pattern) { c = static_cast<char>('a' + code % 3); code /= 3; }
            for (int w = 0; w < combinations; ++w) {
                std::vector<std::string> words(length);
                code = w;
                for (auto& word : words) { word = alphabet[code % 3]; code /= 3; }
                assert(solution.wordPattern(pattern,join(words)) == pairwiseOracle(pattern,words));
                ++exhaustive;
            }
        }
    }
    assert(exhaustive == 66429);
    assert(solution.wordPattern("a",std::string(3000,'x')));
    assert(solution.wordPattern(std::string(300,'a'),join(std::vector<std::string>(300,"x"))));
    std::cout << "12 literal cases, 66429 exhaustive pairs and 2 size boundaries passed\n";
}
