#include <string>
#include <vector>

class Solution {
public:
    bool wordBreak(std::string s, std::vector<std::string>& wordDict) {
        std::vector<char> reachable(s.size() + 1, false);
        reachable[0] = true;
        for (std::size_t start = 0; start < s.size(); ++start) {
            if (!reachable[start]) continue;
            for (const auto& word : wordDict) {
                const auto end = start + word.size();
                if (end <= s.size() && s.compare(start, word.size(), word) == 0)
                    reachable[end] = true;
            }
        }
        return reachable[s.size()];
    }
};
