int guess(int num);

class Solution {
public:
    int guessNumber(int n) {
        int low = 1;
        int high = n;
        while (low < high) {
            const int middle = low + (high - low) / 2;
            const int response = guess(middle);
            if (response == 0) return middle;
            if (response < 0) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }
        return low;
    }
};
