#include <vector>

class Solution {
public:
    bool canPlaceFlowers(std::vector<int>& flowerbed, int n) {
        if (n == 0) return true;
        const int size = static_cast<int>(flowerbed.size());
        for (int i = 0; i < size; ++i) {
            if (flowerbed[i] == 0 && (i == 0 || flowerbed[i - 1] == 0)
                && (i + 1 == size || flowerbed[i + 1] == 0)) {
                flowerbed[i] = 1;
                if (--n == 0) return true;
            }
        }
        return false;
    }
};
