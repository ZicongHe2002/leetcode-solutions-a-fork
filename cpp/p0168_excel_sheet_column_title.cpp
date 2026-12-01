#include <algorithm>
#include <string>

class Solution {
public:
    std::string convertToTitle(int columnNumber) {
        const char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        std::string title;
        while (columnNumber > 0) {
            --columnNumber;
            title.push_back(alphabet[columnNumber % 26]);
            columnNumber /= 26;
        }
        std::reverse(title.begin(), title.end());
        return title;
    }
};
