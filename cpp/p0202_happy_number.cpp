class Solution {
    static int nextNumber(int number) {
        int sum = 0;
        while (number != 0) {
            const int digit = number % 10;
            sum += digit * digit;
            number /= 10;
        }
        return sum;
    }

public:
    bool isHappy(int n) {
        int slow = n;
        int fast = n;
        do {
            slow = nextNumber(slow);
            fast = nextNumber(nextNumber(fast));
        } while (slow != fast);
        return slow == 1;
    }
};
