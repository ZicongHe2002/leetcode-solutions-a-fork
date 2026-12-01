#include <string>

class Solution {
public:
    int titleToNumber(std::string columnTitle) {
        const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        int number = 0;
        for (char letter : columnTitle) {
            const int digit = static_cast<int>(alphabet.find(letter)) + 1;
            number = number * 26 + digit;
        }
        return number;
    }
};
