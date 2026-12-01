#include <array>
#include <sstream>
#include <string>
#include <unordered_set>

class Solution {
public:
    bool wordPattern(std::string pattern, std::string s) {
        std::array<std::string,26> mapped{};
        std::unordered_set<std::string> usedWords;
        std::istringstream words(s);
        std::string word;
        for (char letter : pattern) {
            if (!(words >> word)) return false;
            std::string& assigned = mapped[letter - 'a'];
            if (assigned.empty()) {
                if (!usedWords.insert(word).second) return false;
                assigned = word;
            } else if (assigned != word) {
                return false;
            }
        }
        return !(words >> word);
    }
};
