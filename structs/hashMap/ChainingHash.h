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

    size_t hashFunc(const K& key) {
        hash<K> h;
        return h(key) % capacity;
    }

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

    // Добавление элемента в хеш-таблицу
    void put(const K& key, const V val) {
        size_t hash = hashFunc(key);
        Node<K,V>* curr = buckets[hash];

        // Проверка на наличие значения
        while (curr) {
            if (curr->key == key) {
                curr->value = val;
                return;
            }
            curr = curr->next;
        }

        Node<K,V>* newNode = new Node(key, val);
        newNode->next = buckets[hash];
        buckets[hash] = newNode;
        size++;
    }

    // Получение элемента из хеш-таблицы
    V* get(const K& key) {
        size_t hash = hashFunc(key);
        Node<K,V>* curr = buckets[hash];

        while (curr) {
            if (curr->key == key)
                return &(curr->value);
            curr = curr->next;
        }
        return nullptr;
    }

    // Удаление элемента из хеш-таблицы
    void remove(const K& key) {
        size_t hash = hashFunc(key);
        Node<K,V>* curr = buckets[hash];
        Node<K,V>* prev = nullptr;

        while (curr) {
            if (curr->key == key) {
                if (!prev) {
                    buckets[hash] = curr->next;
                } else {
                    prev->next = curr->next;
                }
                delete curr;
                size--;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    // Печать элементов
    void print() {
        for (int i = 0; i < capacity; ++i) {
            cout << "[" << i << "]: ";
            Node<K,V>* curr = buckets[i];
            while (curr) {
                cout << "{" << curr->key << ": " << curr->value << "} -> ";
                curr = curr->next;
            }
            cout << "null" << endl;
        }
    }
};


//     ~ChainingHash() {
//         for (int i = 0; i < capacity; ++i) {
//             Node<K,V>* curr = buckets[i];
//             while (curr) {
//                 Node<K,V>* deleteNode = curr;
//                 curr = curr->next;
//                 delete deleteNode;
//             }
//         }
//     }
// };
