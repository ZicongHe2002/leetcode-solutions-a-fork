#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "../../cpp/p0093_restore_ip_addresses.cpp"

bool validOctet(const std::string& part) {
    if (part.empty() || part.size() > 3) return false;
    const int value = std::stoi(part);
    return value <= 255 && std::to_string(value) == part;
}

std::set<std::string> oracle(const std::string& s) {
    // Enumerate every placement of three cuts, independent of recursive construction.
    std::set<std::string> result;
    for (std::size_t a = 1; a < s.size(); ++a) {
        for (std::size_t b = a + 1; b < s.size(); ++b) {
            for (std::size_t c = b + 1; c < s.size(); ++c) {
                const auto p = s.substr(0, a), q = s.substr(a, b - a);
                const auto r = s.substr(b, c - b), t = s.substr(c);
                if (validOctet(p) && validOctet(q) && validOctet(r) && validOctet(t))
                    result.insert(p + "." + q + "." + r + "." + t);
            }
        }
    }
    return result;
}

void checkExpected(Solution& solution, const std::string& s,
                   const std::set<std::string>& expected) {
    const auto actual = solution.restoreIpAddresses(s);
    const std::set<std::string> distinct(actual.begin(), actual.end());
    assert(distinct.size() == actual.size()); // Duplicate answers are invalid too.
    assert(distinct == expected);
    for (const auto& address : actual) {
        std::string digits;
        int dots = 0;
        for (char ch : address) { if (ch == '.') ++dots; else digits += ch; }
        assert(dots == 3 && digits == s);
    }
}

int main() {
    Solution solution;
    checkExpected(solution, "0000", {"0.0.0.0"});
    checkExpected(solution, "1111", {"1.1.1.1"});
    checkExpected(solution, "25525511135", {"255.255.11.135", "255.255.111.35"});
    checkExpected(solution, "010010", {"0.10.0.10", "0.100.1.0"});
    checkExpected(solution, "101023", {"1.0.10.23", "1.0.102.3", "10.1.0.23", "10.10.2.3", "101.0.2.3"});
    checkExpected(solution, "255255255255", {"255.255.255.255"});
    checkExpected(solution, "256256256256", {});
    checkExpected(solution, "00000", {});
    checkExpected(solution, "1", {});
    checkExpected(solution, "123", {});
    checkExpected(solution, std::string(20, '1'), {});
    const std::string alphabet = "01256";
    int cases = 0, combinations = 5;
    for (int length = 1; length <= 7; ++length, combinations *= 5) {
        for (int code = 0; code < combinations; ++code) {
            int encoded = code;
            std::string s(length, '0');
            for (char& ch : s) { ch = alphabet[encoded % 5]; encoded /= 5; }
            checkExpected(solution, s, oracle(s));
            ++cases;
        }
    }
    assert(cases == 97655);
    for (const std::string& s : {std::string(8, '1'), std::string(9, '2'),
                               std::string(10, '5'), std::string(11, '0'),
                               std::string(12, '1'), std::string(13, '1'),
                               std::string("192168011"), std::string("2502550255")}) {
        checkExpected(solution, s, oracle(s));
    }
    std::cout << "97655 exhaustive strings, 11 literal expectations and 8 long/boundary cases passed; sets, uniqueness and digit preservation checked\n";
}
