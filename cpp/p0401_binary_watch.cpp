#include <bitset>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<std::string> readBinaryWatch(int turnedOn) {
        std::vector<std::string> result;
        for (int hour = 0; hour < 12; ++hour) {
            for (int minute = 0; minute < 60; ++minute) {
                const int lit = static_cast<int>(std::bitset<4>(hour).count() +
                                                  std::bitset<6>(minute).count());
                if (lit == turnedOn) {
                    result.push_back(std::to_string(hour) + ":" +
                                     (minute < 10 ? "0" : "") + std::to_string(minute));
                }
            }
        }
        return result;
    }
};
