#include <vector>

class MyHashSet {
    std::vector<unsigned char> present;

public:
    MyHashSet() : present(1000001, 0) {}

    void add(int key) {
        present[key] = 1;
    }

    void remove(int key) {
        present[key] = 0;
    }

    bool contains(int key) {
        return present[key] != 0;
    }
};
