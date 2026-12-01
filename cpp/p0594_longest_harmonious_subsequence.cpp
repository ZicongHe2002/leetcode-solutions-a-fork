#include <algorithm>
#include <unordered_map>
#include <vector>

class Solution {
public:
    int findLHS(std::vector<int>& nums) {
        std::unordered_map<int, int> frequency;
        for (int value : nums) ++frequency[value];
        int best = 0;
        for (const auto& entry : frequency) {
            const auto next = frequency.find(entry.first + 1);
            if (next != frequency.end()) best = std::max(best, entry.second + next->second);
        }
        return best;
    }
};
