#include <cstddef>
#include <queue>

class MyStack {
    std::queue<int> items;

public:
    MyStack() = default;
    void push(int x) {
        const std::size_t oldSize = items.size();
        items.push(x);
        for (std::size_t i = 0; i < oldSize; ++i) {
            items.push(items.front());
            items.pop();
        }
    }
    int pop() {
        const int value = items.front();
        items.pop();
        return value;
    }
    int top() { return items.front(); }
    bool empty() { return items.empty(); }
};
