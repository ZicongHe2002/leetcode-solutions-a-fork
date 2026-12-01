#include <cassert>
#include <iostream>
#include <random>
#include <string>
#include <tuple>
#include <vector>

#include "../../cpp/p0205_isomorphic_strings.cpp"

bool relationOracle(const std::string& s, const std::string& t) {
    for (std::size_t i = 0; i < s.size(); ++i)
        for (std::size_t j = 0; j < i; ++j)
            if ((s[i] == s[j]) != (t[i] == t[j])) return false;
    return true;
}

void check(Solution& solution, const std::string& s, const std::string& t, bool expected) {
    assert(s.size() == t.size());
    assert(relationOracle(s, t) == expected);
    assert(solution.isIsomorphic(s, t) == expected);
}

std::string ternary(int code, int length) {
    std::string result(length, 'a');
    for (char& value : result) { value += code % 3; code /= 3; }
    return result;
}

int main() {
    Solution solution;
    const std::vector<std::tuple<std::string,std::string,bool>> fixtures{
        {"egg","add",true}, {"f11","b23",false}, {"paper","title",true},
        {"ab","aa",false}, {"aa","ab",false}, {"abc","abc",true},
        {std::string("\0a\0",3),std::string("\1b\1",3),true},
        {std::string(1,char(127)),std::string(1,char(0)),true}
    };
    for (const auto& item : fixtures)
        check(solution, std::get<0>(item), std::get<1>(item), std::get<2>(item));
    int combinations = 1;
    int exhaustive = 0;
    for (int length = 1; length <= 5; ++length) {
        combinations *= 3;
        for (int a = 0; a < combinations; ++a) {
            const auto s = ternary(a, length);
            for (int b = 0; b < combinations; ++b) {
                const auto t = ternary(b, length);
                check(solution, s, t, relationOracle(s, t));
                ++exhaustive;
            }
        }
    }
    assert(exhaustive == 66429);
    std::mt19937 rng(205);
    std::uniform_int_distribution<int> lengthDistribution(1,40), ascii(0,127);
    for (int trial = 0; trial < 1000; ++trial) {
        std::string s(lengthDistribution(rng), '\0'), t(s.size(), '\0');
        for (char& c : s) c = static_cast<char>(ascii(rng));
        for (char& c : t) c = static_cast<char>(ascii(rng));
        check(solution, s, t, relationOracle(s,t));
    }
    std::string s(50000, '\0'), t(50000, '\0');
    for (int i = 0; i < 50000; ++i) { s[i] = char(i % 128); t[i] = char(127 - i % 128); }
    assert(solution.isIsomorphic(s,t));
    t.back() = char(49); // s.back()==79 already maps to48;49 belongs to78.
    assert(!solution.isIsomorphic(s,t));
    std::cout << "8 fixtures, 66429 exhaustive pairs, 1000 seeded ASCII pairs and 2 maximum-size cases passed\n";
}
