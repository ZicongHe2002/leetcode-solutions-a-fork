#include <cassert>
#include <iostream>
#include <vector>

#include "../../cpp/p0744_find_smallest_letter_greater_than_target.cpp"

char reference(const std::vector<char>& letters, char target) {
    for (char letter : letters) {
        if (letter > target) return letter;
    }
    return letters.front();
}

void check(std::vector<char> letters, char target, char expected) {
    const auto original = letters;
    Solution solution;
    assert(solution.nextGreatestLetter(letters, target) == expected);
    assert(letters == original);
}

void enumerate(std::vector<char>& letters, int start, int& arrays) {
    const char alphabet[] = {'a', 'c', 'm', 'z'};
    if (letters.size() >= 2 && letters.front() != letters.back()) {
        for (char target = 'a'; target <= 'z'; ++target) {
            check(letters, target, reference(letters, target));
        }
        ++arrays;
    }
    if (letters.size() == 10) return;
    for (int i = start; i < 4; ++i) {
        letters.push_back(alphabet[i]);
        enumerate(letters, i, arrays);
        letters.pop_back();
    }
}

int main() {
    check({'c', 'f', 'j'}, 'a', 'c');
    check({'c', 'f', 'j'}, 'c', 'f');
    check({'c', 'f', 'j'}, 'd', 'f');
    check({'c', 'f', 'j'}, 'j', 'c');
    check({'c', 'f', 'j'}, 'z', 'c');
    check({'c', 'f', 'j'}, 'b', 'c');
    check({'x', 'x', 'y', 'y'}, 'z', 'x');
    check({'a', 'a', 'c'}, 'a', 'c');
    check({'a', 'z'}, 'y', 'z');
    check({'a', 'z'}, 'z', 'a');
    std::vector<char> letters;
    int arrays = 0;
    enumerate(letters, 0, arrays);
    assert(arrays == 960);
    std::vector<char> large(10000, 'a');
    for (int i = 5000; i < 10000; ++i) large[i] = 'z';
    for (char target = 'a'; target <= 'z'; ++target) {
        check(large, target, target == 'z' ? 'a' : 'z');
    }
    large.assign(10000, 'a');
    large.back() = 'b';
    for (char target = 'a'; target <= 'z'; ++target) {
        check(large, target, target == 'a' ? 'b' : 'a');
    }
    std::cout << "10 literals, 24960 exhaustive array-target cases and 52 length-10000 cases passed\n";
}
