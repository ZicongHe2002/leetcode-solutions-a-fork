#include <cassert>
#include <iostream>
#include <string>

#include "../../cpp/p0551_student_attendance_record_i.cpp"

bool searchOracle(const std::string& record) {
    return record.find('A') == record.rfind('A') && record.find("LLL") == std::string::npos;
}

int main() {
    Solution solution;
    assert(solution.checkRecord("PPALLP"));
    assert(!solution.checkRecord("PPALLL"));
    assert(solution.checkRecord("A"));
    assert(solution.checkRecord("P"));
    assert(solution.checkRecord("L"));
    assert(!solution.checkRecord("AA"));
    assert(solution.checkRecord("LLALL"));
    assert(solution.checkRecord("LLPLL"));
    assert(solution.checkRecord("LPLPL"));
    assert(!solution.checkRecord("ALPLA"));
    const char alphabet[] = {'A', 'L', 'P'};
    int cases = 0;
    int combinations = 1;
    for (int length = 1; length <= 10; ++length) {
        combinations *= 3;
        for (int encoding = 0; encoding < combinations; ++encoding) {
            std::string record(length, 'P');
            int remaining = encoding;
            for (char& state : record) {
                state = alphabet[remaining % 3];
                remaining /= 3;
            }
            assert(solution.checkRecord(record) == searchOracle(record));
            ++cases;
        }
    }
    assert(cases == 88572);
    assert(solution.checkRecord(std::string(1000, 'P')));
    assert(!solution.checkRecord(std::string(1000, 'L')));
    std::string alternating;
    for (int index = 0; index < 500; ++index) alternating += "LP";
    assert(solution.checkRecord(alternating));
    std::string record(1000, 'P');
    record.front() = 'A';
    assert(solution.checkRecord(record));
    record.back() = 'A';
    assert(!solution.checkRecord(record));
    record.replace(997, 3, "LLL");
    assert(!solution.checkRecord(record));
    std::cout << "10 literal, " << cases << " ternary-record and 6 maximum-length cases passed\n";
}
