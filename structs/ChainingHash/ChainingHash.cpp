#include <fstream>
#include "ChainingHash.h"

using namespace std;

template <typename K, typename V>
size_t ChainingHash<K, V>::hashFunc(const K& key) {
    hash<K> h;
    return h(key) % capacity;
}


// Добавление элемента в хеш-таблицу
template <typename K, typename V>
bool ChainingHash<K, V>::put(const K& key, const V val) {
    size_t hash = hashFunc(key);
    Node<K,V>* curr = buckets[hash];

    // Проверка на наличие значения
    while (curr) {
        if (curr->key == key) {
            curr->value = val;
            return true;
        }
        curr = curr->next;
    }

    Node<K,V>* newNode = new Node(key, val);
    newNode->next = buckets[hash];
    buckets[hash] = newNode;
    size++;

    return true;
}

// Получение элемента из хеш-таблицы
template <typename K, typename V>
V* ChainingHash<K, V>::get(const K& key) {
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
template <typename K, typename V>
void ChainingHash<K, V>::remove(const K& key) {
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
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Печать элементов
template <typename K, typename V>
void ChainingHash<K, V>::print() {
    for (int i = 0; i < capacity; ++i) {
        cout << "[" << i << "]: ";
        Node<K,V>* curr = buckets[i];
        while (curr) {
            cout << "{" << curr->key << ": " << curr->value << "} -> ";
            curr = curr->next;
        }
        cout << "null" << endl;
    }
    // cout << endl;
}



template <typename K, typename V>
bool ChainingHash<K, V>::serialize(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));

    for (int i = 0; i < capacity; ++i) {
        Node<K,V>* curr = buckets[i];
        int chainSize = 0;
        Node<K,V>* temp = curr;
        while (temp) {
            chainSize++;
            temp = temp->next;
        }

        file.write(reinterpret_cast<const char*>(&chainSize), sizeof(chainSize));

        while (curr) {
            size_t keySize = curr->key.size();
            file.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
            file.write(curr->key.c_str(), keySize);

            size_t valueSize = curr->value.size();
            file.write(reinterpret_cast<const char*>(&valueSize), sizeof(valueSize));
            file.write(curr->value.c_str(), valueSize);

            curr = curr->next;
        }
    }

    file.close();
    return true;
}

template <typename K, typename V>
bool ChainingHash<K, V>::deserialize(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < capacity; ++i) {
        Node<K,V>* curr = buckets[i];
        while (curr) {
            Node<K,V>* deleteNode = curr;
            curr = curr->next;
            delete deleteNode;
        }
    }

    file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
    file.read(reinterpret_cast<char*>(&size), sizeof(size));

    buckets.resize(capacity, nullptr);

    for (int i = 0; i < capacity; ++i) {
        int chainSize;
        file.read(reinterpret_cast<char*>(&chainSize), sizeof(chainSize));

        Node<K,V>** curr = &buckets[i];
        for (int j = 0; j < chainSize; ++j) {
            size_t keySize;
            file.read(reinterpret_cast<char*>(&keySize), sizeof(keySize));

            char* keyBuffer = new char[keySize + 1];
            file.read(keyBuffer, keySize);
            keyBuffer[keySize] = '\0';
            K key = K(keyBuffer);
            delete[] keyBuffer;

            size_t valueSize;
            file.read(reinterpret_cast<char*>(&valueSize), sizeof(valueSize));

            char* valueBuffer = new char[valueSize + 1];
            file.read(valueBuffer, valueSize);
            valueBuffer[valueSize] = '\0';
            V value = V(valueBuffer);
            delete[] valueBuffer;

            *curr = new Node<K,V>(key, value);
            curr = &((*curr)->next);
        }
        *curr = nullptr;
    }

    file.close();
    return true;
}


template class ChainingHash<int, int>;
template class ChainingHash<int, string>;
template class ChainingHash<string, int>;
template class ChainingHash<string, string>;