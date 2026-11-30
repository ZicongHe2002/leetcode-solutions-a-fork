#include <vector>
#include <utility>

class Solution {
public:
    std::vector<std::vector<int>> permute(std::vector<int>& nums) {
        std::vector<int> working = nums;
        std::vector<std::vector<int>> result;
        auto visit = [&](auto&& self, std::size_t index) -> void {
            if (index == working.size()) {
                result.push_back(working);
                return;
            }
            for (std::size_t candidate = index; candidate < working.size(); ++candidate) {
                std::swap(working[index], working[candidate]);
                self(self, index + 1);
                std::swap(working[index], working[candidate]);
            }
        };
        visit(visit, 0);
        return result;
    }
};
