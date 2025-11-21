#include <fstream>
#include "OpenAddrHash.h"

using namespace std;

template <typename K, typename V>
size_t OpenAddrHash<K, V>::hashFunc(const K& key) {
    hash<K> h;
    return h(key) % capacity;
}

template <typename K, typename V>
bool OpenAddrHash<K, V>::put(const K& key, const V& val) {
    if (size >= capacity) {
        cout << "Хеш-таблица переполнена" << endl;
        return false;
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
            return true;
        }

        if (buckets[index]->status == HashStatus::TAKEN &&
            buckets[index]->key == key) {
            buckets[index]->value = val;
            return true;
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
        return true;
    }
}


template <typename K, typename V>
HashEntry<K,V>* OpenAddrHash<K, V>::get(const K& key) {
    const size_t hash = hashFunc(key);
    int i {};

    while (i < capacity) {
        size_t index = (hash + i) % capacity;

        if (!buckets[index]) return nullptr;
        if (buckets[index]->status == HashStatus::DELETED) return nullptr;

        if (buckets[index]->status == HashStatus::TAKEN
            && buckets[index]->key == key) {
            return buckets[index];
            }
        i++;
    }
}


template <typename K, typename V>
void OpenAddrHash<K, V>::remove(const K& key) {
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

template <typename K, typename V>
void OpenAddrHash<K, V>::print() {
    for (int i = 0; i < capacity; ++i) {
        cout << "[" << i << "]: ";

        if (!buckets[i]) {
            cout << "null" << endl;
            continue;
        }

        switch (buckets[i]->status) {
            case HashStatus::TAKEN:
                cout << "{" << buckets[i]->key << ": " << buckets[i]->value << "}" << endl;
            break;
            case HashStatus::DELETED:
                cout << "DELETED" << endl;
            break;
        }
    }
    cout << endl;
}

template <typename K, typename V>
bool OpenAddrHash<K, V>::serialize(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    file.write(reinterpret_cast<const char*>(&size), sizeof(size));

    for (int i = 0; i < capacity; ++i) {
        int statusValue = 0;
        if (buckets[i]) {
            statusValue = static_cast<int>(buckets[i]->status);
        }
        file.write(reinterpret_cast<const char*>(&statusValue), sizeof(statusValue));

        if (buckets[i] && buckets[i]->status == HashStatus::TAKEN) {
            size_t keySize = buckets[i]->key.size();
            file.write(reinterpret_cast<const char*>(&keySize), sizeof(keySize));
            file.write(buckets[i]->key.c_str(), keySize);

            size_t valueSize = buckets[i]->value.size();
            file.write(reinterpret_cast<const char*>(&valueSize), sizeof(valueSize));
            file.write(buckets[i]->value.c_str(), valueSize);
        }
    }

    file.close();
    return true;
}

template <typename K, typename V>
bool OpenAddrHash<K, V>::deserialize(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < capacity; ++i) {
        if (buckets[i]) {
            delete buckets[i];
        }
    }

    file.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
    file.read(reinterpret_cast<char*>(&size), sizeof(size));

    buckets.resize(capacity, nullptr);

    for (int i = 0; i < capacity; ++i) {
        int statusValue;
        file.read(reinterpret_cast<char*>(&statusValue), sizeof(statusValue));

        if (statusValue != 0) {
            buckets[i] = new HashEntry<K,V>();
            buckets[i]->status = static_cast<HashStatus>(statusValue);

            if (buckets[i]->status == HashStatus::TAKEN) {
                size_t keySize;
                file.read(reinterpret_cast<char*>(&keySize), sizeof(keySize));

                char* keyBuffer = new char[keySize + 1];
                file.read(keyBuffer, keySize);
                keyBuffer[keySize] = '\0';
                buckets[i]->key = K(keyBuffer);
                delete[] keyBuffer;

                size_t valueSize;
                file.read(reinterpret_cast<char*>(&valueSize), sizeof(valueSize));

                char* valueBuffer = new char[valueSize + 1];
                file.read(valueBuffer, valueSize);
                valueBuffer[valueSize] = '\0';
                buckets[i]->value = V(valueBuffer);
                delete[] valueBuffer;
            }
        }
    }

    file.close();
    return true;
}

template class OpenAddrHash<int, int>;
template class OpenAddrHash<int, string>;
template class OpenAddrHash<string, int>;
template class OpenAddrHash<string, string>;