#include <list>
#include <utility>
#include <vector>

class MyHashMap {
    static constexpr int bucketCount = 1009;
    std::vector<std::list<std::pair<int, int>>> buckets;

public:
    MyHashMap() : buckets(bucketCount) {}

    void put(int key, int value) {
        auto& bucket = buckets[key % bucketCount];
        for (auto& entry : bucket) {
            if (entry.first == key) {
                entry.second = value;
                return;
            }
        }
        bucket.emplace_back(key, value);
    }

    int get(int key) {
        const auto& bucket = buckets[key % bucketCount];
        for (const auto& entry : bucket) {
            if (entry.first == key) return entry.second;
        }
        return -1;
    }

    void remove(int key) {
        auto& bucket = buckets[key % bucketCount];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                return;
            }
        }
    }
};
