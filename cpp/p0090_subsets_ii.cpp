#include <algorithm>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> subsetsWithDup(std::vector<int>& nums) {
        auto sorted = nums;
        std::sort(sorted.begin(), sorted.end());
        std::vector<std::vector<int>> result;
        std::vector<int> selected;
        auto visit = [&](auto&& self, std::size_t start) -> void {
            result.push_back(selected);
            for (std::size_t i = start; i < sorted.size(); ++i) {
                if (i > start && sorted[i] == sorted[i - 1]) continue;
                selected.push_back(sorted[i]);
                self(self, i + 1);
                selected.pop_back();
            }
        };
        visit(visit, 0);
        return result;
    }
};
