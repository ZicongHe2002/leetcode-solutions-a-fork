#include <string>

class Solution {
public:
    char findTheDifference(std::string s, std::string t) {
        unsigned int difference = 0;
        for (unsigned char character : s) difference ^= character;
        for (unsigned char character : t) difference ^= character;
        return static_cast<char>(difference);
    }
};
