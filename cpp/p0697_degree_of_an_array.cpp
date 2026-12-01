#include <algorithm>
#include <unordered_map>
#include <vector>

class Solution {
    struct Occurrences {
        int count = 0;
        int first = 0;
        int last = 0;
    };

public:
    int findShortestSubArray(std::vector<int>& nums) {
        std::unordered_map<int, Occurrences> occurrences;
        int degree = 0;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            auto& entry = occurrences[nums[i]];
            if (entry.count == 0) entry.first = i;
            entry.last = i;
            degree = std::max(degree, ++entry.count);
        }
        int best = static_cast<int>(nums.size());
        for (const auto& item : occurrences) {
            const auto& entry = item.second;
            if (entry.count == degree) best = std::min(best, entry.last - entry.first + 1);
        }
        return best;
    }
};
