#pragma once

#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

template <typename K, typename V>
struct Node {
    K key;
    V value;
    Node* next;

    Node(K k, V v): key(move(k)), value(move(v)), next(nullptr) {}
};

template <typename K, typename V>
class ChainingHash {
    vector<Node<K,V>*> buckets;
    int size;
    int capacity;

    size_t hashFunc(const K& key);

public:
    ChainingHash(): capacity(10), size(0) {
        buckets.resize(capacity, nullptr);
    }
    ChainingHash(int cap): capacity(cap), size(0) {
        buckets.resize(capacity, nullptr);
    }
    ~ChainingHash() {
        for (int i = 0; i < capacity; ++i) {
            Node<K,V>* curr = buckets[i];
            while (curr) {
                Node<K,V>* deleteNode = curr;
                curr = curr->next;
                delete deleteNode;
            }
        }
    }

    bool put(const K& key, const V val);
    V* get(const K& key);
    void remove(const K& key);
    void print();

    bool serialize(const string& filename) const;
    bool deserialize(const string& filename);
};
