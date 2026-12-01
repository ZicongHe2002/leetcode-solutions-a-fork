#include <vector>

class Solution {
public:
    std::vector<int> constructRectangle(int area) {
        int bestWidth = 1;
        for (int width = 1; width <= area / width; ++width) {
            if (area % width == 0) bestWidth = width;
        }
        return {area / bestWidth, bestWidth};
    }
};
