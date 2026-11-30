#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> subsets(std::vector<int>& nums) {
        std::vector<std::vector<int>> result;
        std::vector<int> selected;
        auto visit = [&](auto&& self, std::size_t index) -> void {
            if (index == nums.size()) {
                result.push_back(selected);
                return;
            }
            self(self, index + 1);
            selected.push_back(nums[index]);
            self(self, index + 1);
            selected.pop_back();
        };
        visit(visit, 0);
        return result;
    }
};
