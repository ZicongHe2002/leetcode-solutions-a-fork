class Solution {
public:
    int arrangeCoins(int n) {
        long long low = 0;
        long long high = n;
        while (low < high) {
            const long long middle = low + (high - low + 1) / 2;
            const long long needed = middle * (middle + 1) / 2;
            if (needed <= n) {
                low = middle;
            } else {
                high = middle - 1;
            }
        }
        return static_cast<int>(low);
    }
};
