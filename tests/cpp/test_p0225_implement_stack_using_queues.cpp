#include <cassert>
#include <iostream>
#include <random>
#include <vector>

#include "../../cpp/p0225_implement_stack_using_queues.cpp"

void explore(MyStack actual, const std::vector<int>& expected, int depth, int& states) {
    ++states;
    assert(actual.empty() == expected.empty());
    if (!expected.empty()) assert(actual.top() == expected.back());
    if (depth == 0) return;
    for (int value : {1,9}) {
        auto next = actual;
        auto model = expected;
        next.push(value);
        model.push_back(value);
        explore(next, model, depth - 1, states);
    }
    if (!expected.empty()) {
        auto next = actual;
        auto model = expected;
        assert(next.pop() == model.back());
        model.pop_back();
        explore(next, model, depth - 1, states);
        next = actual;
        assert(next.top() == expected.back());
        explore(next, expected, depth - 1, states);
    }
    assert(actual.empty() == expected.empty());
    explore(actual, expected, depth - 1, states);
}

int main() {
    MyStack sample;
    assert(sample.empty());
    sample.push(1);
    sample.push(2);
    assert(sample.top() == 2);
    assert(sample.pop() == 2);
    assert(!sample.empty());
    assert(sample.pop() == 1);
    assert(sample.empty());
    int states = 0;
    explore(MyStack{}, {}, 6, states);
    std::mt19937 rng(225);
    std::uniform_int_distribution<int> operation(0,3), value(1,9);
    for (int trial = 0; trial < 200; ++trial) {
        MyStack actual;
        std::vector<int> model;
        for (int step = 0; step < 50; ++step) {
            int action = operation(rng);
            if (model.empty() && (action == 1 || action == 2)) action = 0;
            if (action == 0) {
                const int x = value(rng);
                actual.push(x);
                model.push_back(x);
            } else if (action == 1) {
                assert(actual.pop() == model.back());
                model.pop_back();
            } else if (action == 2) {
                assert(actual.top() == model.back());
            } else {
                assert(actual.empty() == model.empty());
            }
            assert(actual.empty() == model.empty());
        }
    }
    MyStack boundary;
    for (int i = 0; i < 50; ++i) boundary.push(i % 9 + 1);
    for (int i = 49; i >= 0; --i) assert(boundary.pop() == i % 9 + 1);
    std::cout << "literal trace, " << states << " exhaustive prefix states, 200 seeded 100-call traces and 100-call boundary passed\n";
}
