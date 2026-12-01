#include <string>

class Solution {
public:
    bool checkRecord(std::string s) {
        int absences = 0;
        int lateStreak = 0;
        for (char state : s) {
            if (state == 'A') ++absences;
            lateStreak = state == 'L' ? lateStreak + 1 : 0;
            if (absences >= 2 || lateStreak >= 3) return false;
        }
        return true;
    }
};
