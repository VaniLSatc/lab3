#include <iostream>
#include "Queue.h"

using namespace std;


// Получение размера очереди
int Queue::getLength() const {
    return size;
}

// Добавление элемента в очередь
void Queue::enqueue(const string& value) {
    QNode* newNode = new QNode(value);

    if (!rear) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    size++;
}

// Удаление элемента из очереди
string Queue::dequeue() {
    if (!front) return "";
    auto dequeuedElem = front->data;

    QNode* tmp = front;
    front = front->next;
    if (!front) {
        rear = nullptr;
    }

    delete tmp;
    size--;

    return dequeuedElem;
}

// Печать очереди
void Queue::print() const {
    if (!front) {
        cout << "Очередь пустая" << endl;
        return;
    }

    cout << "[ ";
    QNode* curr = front;
    while (curr) {
        cout << curr->data << " ";
        curr = curr->next;
    }
    cout << "]" << endl;
}

// Очистка очереди
void Queue::clear() {
    while (front) {
        dequeue();
    }
}

