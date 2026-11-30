#include "../../cpp/p0058_length_of_last_word.cpp"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

// Independent forward tokenization, valid because the contract uses ASCII spaces.
int tokenOracle(const std::string& input) {
    std::istringstream stream(input);
    std::string word;
    int length = 0;
    while (stream >> word) length = static_cast<int>(word.size());
    return length;
}

int main() {
    Solution solution;
    assert(solution.lengthOfLastWord("x") == 1);
    assert(solution.lengthOfLastWord("  x") == 1);
    assert(solution.lengthOfLastWord("x  ") == 1);
    assert(solution.lengthOfLastWord("ab Cde") == 3);
    assert(solution.lengthOfLastWord("ab   Cde   ") == 3);
    assert(solution.lengthOfLastWord("aa BBBB z") == 1);
    assert(solution.lengthOfLastWord("AbCd") == 4);
    assert(solution.lengthOfLastWord("  a b   CDef  ") == 4);

    const char alphabet[] = {'a', 'Z', ' '};
    int checked = 0, combinations = 1;
    for (int length = 1; length <= 8; ++length) {
        combinations *= 3;
        for (int code = 0; code < combinations; ++code) {
            std::string input(length, ' ');
            int digits = code;
            for (char& value : input) {
                value = alphabet[digits % 3];
                digits /= 3;
            }
            if (input.find_first_not_of(' ') == std::string::npos) continue;
            const int expected = tokenOracle(input);
            assert(expected > 0);
            assert(solution.lengthOfLastWord(input) == expected);
            ++checked;
        }
    }
    assert(checked == 9832);
    assert(solution.lengthOfLastWord(std::string(10000, 'a')) == 10000);
    assert(solution.lengthOfLastWord(std::string(9999, ' ') + "Z") == 1);
    assert(solution.lengthOfLastWord("Z" + std::string(9999, ' ')) == 1);
    assert(solution.lengthOfLastWord(std::string(5000, 'a') + " " +
                                     std::string(4999, 'Z')) == 4999);
    std::cout << "9832 tokenization-oracle strings, 8 literal and 4 maximum-length cases passed\n";
}
