#include <string>

class Solution {
public:
    bool detectCapitalUse(std::string word) {
        int uppercase = 0;
        for (char letter : word) {
            if (letter >= 'A' && letter <= 'Z') ++uppercase;
        }
        const bool firstUpper = word.front() >= 'A' && word.front() <= 'Z';
        return uppercase == 0 || uppercase == static_cast<int>(word.size())
            || (uppercase == 1 && firstUpper);
    }
};
