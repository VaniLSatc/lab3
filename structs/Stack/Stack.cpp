#include <iostream>
#include <fstream>
#include "Stack.h"

using namespace std;


// Добавление элемента в стек
void Stack::push(string val) {
    SNode* newNode = new SNode(val);
    newNode->next = head;
    head = newNode;
    size++;
}

// Удаление элемента из стека
string Stack::pop() {
    SNode* deleteNode = head;
    auto poppedElem = deleteNode->val;

    head = head->next;
    delete deleteNode;
    size--;

    return poppedElem;
}

// Получение верхнего элемента без удаления
string Stack::top() const {
    if (head == nullptr) return "";
    return head->val;
}

// Печать стека
void Stack::print() const {
    SNode* curr = head;

    cout << "top -> ";
    while (curr) {
        cout << curr->val;
        if (curr->next) cout << " -> ";
        curr = curr->next;
    }
    cout << " -> bottom" << endl;
}


bool Stack::serialize(const string& filename) const {
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    file.write(reinterpret_cast<const char*>(&size), sizeof(size));

    SNode* current = head;
    while (current) {
        size_t strLength = current->val.length();
        file.write(reinterpret_cast<const char*>(&strLength), sizeof(strLength));
        file.write(current->val.c_str(), strLength);

        current = current->next;
    }

    file.close();
    return true;
}

bool Stack::deserialize(const string& filename) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        return false;
    }

    while (head) {
        pop();
    }

    int stackSize;
    file.read(reinterpret_cast<char*>(&stackSize), sizeof(stackSize));

    for (int i = 0; i < stackSize; i++) {
        size_t strLength;
        file.read(reinterpret_cast<char*>(&strLength), sizeof(strLength));

        char* buffer = new char[strLength + 1];
        file.read(buffer, strLength);
        buffer[strLength] = '\0';

        push(string(buffer));
        delete[] buffer;
    }

    file.close();
    return true;
}
