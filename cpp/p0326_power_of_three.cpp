class Solution {
public:
    bool isPowerOfThree(int n) {
        // 3^19 is the largest power of three in the signed 32-bit domain.
        return n > 0 && 1162261467 % n == 0;
    }
};
