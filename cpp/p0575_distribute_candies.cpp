#include <algorithm>
#include <unordered_set>
#include <vector>

class Solution {
public:
    int distributeCandies(std::vector<int>& candyType) {
        std::unordered_set<int> types(candyType.begin(), candyType.end());
        return std::min(static_cast<int>(types.size()), static_cast<int>(candyType.size() / 2));
    }
};
