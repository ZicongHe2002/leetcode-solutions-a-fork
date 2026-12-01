class Solution {
public:
    bool checkPerfectNumber(int num) {
        if (num == 1) return false;
        long long sum = 1;
        for (int divisor = 2; divisor <= num / divisor; ++divisor) {
            if (num % divisor != 0) continue;
            sum += divisor;
            const int partner = num / divisor;
            if (partner != divisor) sum += partner;
        }
        return sum == num;
    }
};
