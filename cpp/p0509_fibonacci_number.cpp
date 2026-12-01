class Solution {
public:
    int fib(int n) {
        if (n < 2) return n;
        int previous = 0;
        int current = 1;
        for (int index = 2; index <= n; ++index) {
            const int next = previous + current;
            previous = current;
            current = next;
        }
        return current;
    }
};
