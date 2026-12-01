#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    std::vector<std::string> findRestaurant(std::vector<std::string>& list1, std::vector<std::string>& list2) {
        std::unordered_map<std::string, int> index;
        for (int i = 0; i < static_cast<int>(list1.size()); ++i) index.emplace(list1[i], i);
        int best = static_cast<int>(list1.size() + list2.size());
        std::vector<std::string> result;
        for (int j = 0; j < static_cast<int>(list2.size()); ++j) {
            const auto found = index.find(list2[j]);
            if (found == index.end()) continue;
            const int score = found->second + j;
            if (score < best) {
                best = score;
                result.clear();
            }
            if (score == best) result.push_back(list2[j]);
        }
        return result;
    }
};
