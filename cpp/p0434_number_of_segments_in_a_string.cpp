#include <string>

class Solution {
public:
    int countSegments(std::string s) {
        int segments = 0;
        bool inside = false;
        for (char character : s) {
            if (character == ' ') {
                inside = false;
            } else if (!inside) {
                ++segments;
                inside = true;
            }
        }
        return segments;
    }
};
