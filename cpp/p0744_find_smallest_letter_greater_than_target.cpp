#include <vector>

class Solution {
public:
    char nextGreatestLetter(std::vector<char>& letters, char target) {
        const int n = static_cast<int>(letters.size());
        int left = 0, right = n;
        while (left < right) {
            const int middle = left + (right - left) / 2;
            if (letters[middle] <= target) left = middle + 1;
            else right = middle;
        }
        return left == n ? letters.front() : letters[left];
    }
};
