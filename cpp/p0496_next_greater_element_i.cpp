#include <unordered_map>
#include <vector>

class Solution {
public:
    std::vector<int> nextGreaterElement(std::vector<int>& nums1, std::vector<int>& nums2) {
        std::unordered_map<int, int> next;
        next.reserve(nums2.size());
        std::vector<int> pending;
        for (int value : nums2) {
            while (!pending.empty() && pending.back() < value) {
                next[pending.back()] = value;
                pending.pop_back();
            }
            next.emplace(value, -1);
            pending.push_back(value);
        }
        std::vector<int> result;
        result.reserve(nums1.size());
        for (int value : nums1) result.push_back(next.at(value));
        return result;
    }
};
