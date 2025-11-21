#pragma once

#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Класс перечислений статуса ячейки
enum class HashStatus {
    EMPTY, DELETED, TAKEN
};

// Ячейка хеш-таблицы
template<typename K, typename V>
struct HashEntry {
    K key;
    V value;
    HashStatus status;

    HashEntry(): status(HashStatus::EMPTY) {}
};

template <typename K, typename V>
class OpenAddrHash {
    vector<HashEntry<K,V>*> buckets;
    int size;
    int capacity;

    size_t hashFunc(const K& key);

public:
    OpenAddrHash(): capacity(10), size(0) {
        buckets.resize(capacity, nullptr);
    }
    OpenAddrHash(int cap): capacity(cap), size(0) {
        buckets.resize(capacity, nullptr);
    }

    bool put(const K& key, const V& val);
    HashEntry<K,V>* get(const K& key);
    void remove(const K& key);
    void print();

    bool serialize(const string& filename) const;
    bool deserialize(const string& filename);
};

