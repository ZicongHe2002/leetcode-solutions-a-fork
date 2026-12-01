#include <string>
#include <vector>

class Solution {
public:
    std::string simplifyPath(std::string path) {
        std::vector<std::string> directories;
        std::size_t start = 0;
        while (start < path.size()) {
            while (start < path.size() && path[start] == '/') ++start;
            if (start == path.size()) break;
            std::size_t end = path.find('/', start);
            if (end == std::string::npos) end = path.size();
            const auto part = path.substr(start, end - start);
            if (part == "..") {
                if (!directories.empty()) directories.pop_back();
            } else if (part != ".") {
                directories.push_back(part);
            }
            start = end;
        }
        std::string result;
        result.reserve(path.size());
        for (const auto& directory : directories) {
            result += '/';
            result += directory;
        }
        return result.empty() ? "/" : result;
    }
};
