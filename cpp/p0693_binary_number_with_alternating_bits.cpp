class Solution {
public:
    bool hasAlternatingBits(int n) {
        int previous = n & 1;
        n >>= 1;
        while (n > 0) {
            const int current = n & 1;
            if (current == previous) return false;
            previous = current;
            n >>= 1;
        }
        return true;
    }
};
