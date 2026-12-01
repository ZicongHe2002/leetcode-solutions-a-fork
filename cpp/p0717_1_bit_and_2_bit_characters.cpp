#include <vector>

class Solution {
public:
    bool isOneBitCharacter(std::vector<int>& bits) {
        int ones = 0;
        for (int i = static_cast<int>(bits.size()) - 2;
             i >= 0 && bits[i] == 1; --i) {
            ++ones;
        }
        return ones % 2 == 0;
    }
};
