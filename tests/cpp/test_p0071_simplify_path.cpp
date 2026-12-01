#include "../../cpp/p0071_simplify_path.cpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Reverse cancellation differs from the implementation's forward directory stack.
std::string reverseOracle(const std::string& path) {
    std::istringstream stream(path);
    std::vector<std::string> parts, kept;
    std::string part;
    while (std::getline(stream, part, '/')) {
        if (!part.empty() && part != ".") parts.push_back(part);
    }
    int parents = 0;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
        if (*it == "..") ++parents;
        else if (parents > 0) --parents;
        else kept.push_back(*it);
    }
    std::string result;
    for (auto it = kept.rbegin(); it != kept.rend(); ++it) result += "/" + *it;
    return result.empty() ? "/" : result;
}

void checkExpected(Solution& solution, const std::string& path, const std::string& expected) {
    const auto actual = solution.simplifyPath(path);
    assert(actual == expected);
    assert(solution.simplifyPath(actual) == actual);
}

int main() {
    Solution solution;
    checkExpected(solution, "/", "/");
    checkExpected(solution, "//a///b/.", "/a/b");
    checkExpected(solution, "/../../b/", "/b");
    checkExpected(solution, "/a/../../b/./c/..", "/b");
    checkExpected(solution, "/.../../x", "/x");
    checkExpected(solution, "/.../....", "/.../....");
    checkExpected(solution, "/a./.a/a..b", "/a./.a/a..b");
    checkExpected(solution, "/a/../..", "/");
    checkExpected(solution, "/a/./b/../../c/", "/c");
    checkExpected(solution, "/A_0/../Z9", "/Z9");
    const std::vector<std::string> tokens{"a", "B2", "_", "..", ".", "..."};
    int count = 0, combinations = 1;
    for (int length = 0; length <= 5; ++length) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::string path(1 + code % 3, '/');
            for (int position = 0; position < length; ++position) {
                path += tokens[encoded % 6];
                path += std::string(1 + (code + position) % 3, '/');
                encoded /= 6;
            }
            checkExpected(solution, path, reverseOracle(path));
            ++count;
        }
        combinations *= 6;
    }
    assert(count == 9331);
    checkExpected(solution, std::string(3000, '/'), "/");
    const auto longName = "/" + std::string(2999, 'a');
    checkExpected(solution, longName, longName);
    std::string deep, aboveRoot;
    for (int i = 0; i < 1500; ++i) deep += "/a";
    for (int i = 0; i < 1000; ++i) aboveRoot += "/..";
    checkExpected(solution, deep, deep);
    checkExpected(solution, aboveRoot, "/");
    std::cout << "9331 reverse-oracle paths, 10 literals and 4 length-3000 cases passed; canonical results idempotent\n";
}
