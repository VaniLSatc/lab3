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
    HashEntry(K x, V y): key(x), value(y), status(HashStatus::EMPTY) {}
};

template <typename K, typename V>
class OpenAddrHash {
    vector<HashEntry<K,V>*> buckets;
    int size;
    int capacity;

    size_t hashFunc(const K& key) {
        hash<K> h;
        return h(key) % capacity;
    }

public:
    OpenAddrHash(): capacity(10), size(0) {
        buckets.resize(capacity, nullptr);
    }
    OpenAddrHash(int cap): capacity(cap), size(0) {
        buckets.resize(capacity, nullptr);
    }

    void put(const K& key, const V& val) {
        if (size >= capacity) {
            cout << "Хеш-таблица переполнена" << endl;
            return;
        }
    
        size_t hash = hashFunc(key);
        int deletedIndex = -1;
        int i {};
    
        while (i < capacity) {
            size_t index = (hash + i) % capacity;
    
            if (!buckets[index]) {
                buckets[index] = new HashEntry<K,V>();
                buckets[index]->key = key;
                buckets[index]->value = val;
                buckets[index]->status = HashStatus::TAKEN;
                size++;
                return;
            }
    
            if (buckets[index]->status == HashStatus::EMPTY) {
                buckets[index]->key = key;
                buckets[index]->value = val;
                buckets[index]->status = HashStatus::TAKEN;
                size++;
                return;
            }
    
            if (buckets[index]->status == HashStatus::TAKEN &&
                buckets[index]->key == key) {
                buckets[index]->value = val;
                return;
           }
    
            if (deletedIndex == -1 && buckets[index]->status == HashStatus::DELETED) {
                deletedIndex = index;
            }
            i++;
        }
    
        if (deletedIndex != -1) {
            buckets[deletedIndex]->status = HashStatus::TAKEN;
            buckets[deletedIndex]->key = key;
            buckets[deletedIndex]->value = val;
            size++;
        }
    }

    HashEntry<K,V>* get(const K& key) const {
        const size_t hash = hashFunc(key);
        int i {};

        while (i < capacity) {
            size_t index = (hash + i) % capacity;

            if (!buckets[index]) return nullptr;
            if (buckets[index]->status == HashStatus::EMPTY) return nullptr;

            if (buckets[index]->status == HashStatus::TAKEN
                && buckets[index]->key == key) {
                return buckets[index];
            }
            i++;
        }
        return nullptr;
    }

    void remove(const K& key) {
        size_t hash = hashFunc(key);
        size_t index = hash;
        int i {};

        while (i < capacity) {
            index = (hash + i) % capacity;

            if (buckets[index] &&
                buckets[index]->status == HashStatus::TAKEN &&
                buckets[index]->key == key) {
                buckets[index]->status = HashStatus::DELETED;
                buckets[index]->key = K();
                buckets[index]->value = V();
                size--;
                return;
            }
            i++;
        }
    }

    void print() {
        for (int i = 0; i < capacity; ++i) {
            cout << "[" << i << "]: ";

            if (!buckets[i]) {
                cout << "null" << endl;
                continue;
            }

            switch (buckets[i]->status) {
                case HashStatus::EMPTY:
                    cout << "null" << endl;
                    break;
                case HashStatus::TAKEN:
                    cout << "{" << buckets[i]->key << ": " << buckets[i]->value << "}" << endl;
                    break;
                case HashStatus::DELETED:
                    cout << "DELETED" << endl;
                    break;
            }
        }
    }
};

