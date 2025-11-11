#include <iostream>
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

