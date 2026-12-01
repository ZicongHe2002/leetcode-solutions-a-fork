#include <array>
#include <string>

class Solution {
public:
    bool canConstruct(std::string ransomNote, std::string magazine) {
        std::array<int, 26> available{};
        for (char character : magazine) ++available[character - 'a'];
        for (char character : ransomNote) {
            if (--available[character - 'a'] < 0) return false;
        }
        return true;
    }
};
