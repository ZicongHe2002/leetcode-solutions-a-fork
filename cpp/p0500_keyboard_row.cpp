#include <array>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> findWords(std::vector<std::string>& words) {
        const std::string rows[] = {"qwertyuiop", "asdfghjkl", "zxcvbnm"};
        std::array<int, 26> rowOf{};
        for (int row = 0; row < 3; ++row) {
            for (char letter : rows[row]) rowOf[letter - 'a'] = row;
        }
        const auto letterIndex = [](char letter) {
            return letter >= 'A' && letter <= 'Z' ? letter - 'A' : letter - 'a';
        };
        std::vector<std::string> result;
        for (const auto& word : words) {
            const int row = rowOf[letterIndex(word.front())];
            bool valid = true;
            for (char letter : word) {
                if (rowOf[letterIndex(letter)] != row) {
                    valid = false;
                    break;
                }
            }
            if (valid) result.push_back(word);
        }
        return result;
    }
};
