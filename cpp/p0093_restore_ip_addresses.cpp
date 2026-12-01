#include <string>
#include <vector>

class Solution {
    static void search(const std::string& s, int pos, int parts,
                       std::string& path, std::vector<std::string>& result) {
        const int remaining = static_cast<int>(s.size()) - pos;
        const int needed = 4 - parts;
        if (remaining < needed || remaining > 3 * needed) return;
        if (parts == 4) {
            result.push_back(path);
            return;
        }
        int value = 0;
        for (int length = 1; length <= 3 && pos + length <= static_cast<int>(s.size()); ++length) {
            if (length > 1 && s[pos] == '0') break;
            value = value * 10 + s[pos + length - 1] - '0';
            if (value > 255) break;
            const auto oldSize = path.size();
            if (parts > 0) path += '.';
            path.append(s, pos, length);
            search(s, pos + length, parts + 1, path, result);
            path.resize(oldSize);
        }
    }

public:
    std::vector<std::string> restoreIpAddresses(std::string s) {
        if (s.size() < 4 || s.size() > 12) return {};
        std::vector<std::string> result;
        std::string path;
        search(s, 0, 0, path, result);
        return result;
    }
};
