class Solution {
public:
    bool isPerfectSquare(int num) {
        long long left = 1;
        long long right = num;
        while (left <= right) {
            const long long middle = left + (right-left) / 2;
            const long long square = middle * middle;
            if (square == num) return true;
            if (square < num) left = middle + 1;
            else right = middle - 1;
        }
        return false;
    }
};
