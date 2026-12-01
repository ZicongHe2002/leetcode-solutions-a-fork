#include <algorithm>
#include <string>

class Solution {
public:
    std::string licenseKeyFormatting(std::string s, int k) {
        std::string result;
        int groupSize = 0;
        for (auto position = s.rbegin(); position != s.rend(); ++position) {
            char character = *position;
            if (character == '-') continue;
            if (groupSize == k) {
                result.push_back('-');
                groupSize = 0;
            }
            if (character >= 'a' && character <= 'z') {
                character = static_cast<char>(character - 'a' + 'A');
            }
            result.push_back(character);
            ++groupSize;
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};
