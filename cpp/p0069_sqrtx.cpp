class Solution {
public:
    int mySqrt(int x) {
        if (x < 2) return x;
        int low = 1, high = x / 2 + 1, answer = 0;
        while (low <= high) {
            const int middle = low + (high - low) / 2;
            if (middle <= x / middle) {
                answer = middle;
                low = middle + 1;
            } else {
                high = middle - 1;
            }
        }
        return answer;
    }
};
