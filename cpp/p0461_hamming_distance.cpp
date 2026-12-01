class Solution {
public:
    int hammingDistance(int x, int y) {
        unsigned int different = static_cast<unsigned int>(x) ^ static_cast<unsigned int>(y);
        int distance = 0;
        while (different != 0) {
            different &= different - 1U;
            ++distance;
        }
        return distance;
    }
};
