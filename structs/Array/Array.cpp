#include <iostream>
#include "Array.h"

using namespace std;


// Удвоение вместимости массива
void Array::doubleCapacity() {
    int newCapacity = capacity * 2;
    if (newCapacity == 0) newCapacity = 1;

    string* newData = new string[newCapacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

// Очистка массива
void Array::clearArray() {
    delete[] data;
    data = new string[capacity];
    size = 0;
}

// Поиск элемента
int Array::find(string value) const {
    for (int i = 0; i < size; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return -1;
}



// Получение длины массива
int Array::getLength() const  {
    return size;
}

// Добавление элемента в конец массива
void Array::pushBack(string value) {
    if (size >= capacity) {
        doubleCapacity();
    }
    data[size] = value;
    size++;
}

// Добавление элемента по индексу
void Array::pushByIndex(string value, int index) {
    if (index > size) {
        cerr << "Указанный индекс превышает размер массива" << endl;
        return;
    }

    if (size >= capacity) {
        doubleCapacity();
    }

    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }

    data[index] = value;
    size++;
}


// Получение элемента по индексу
string Array::getByIndex(int index) const {
    if (index >= size || index < 0) {
        cerr << "Указанный индекс не соответствует требованиям" << endl;
        return "";
    }
    return data[index];
}

// Удаление элемента по индексу
void Array::deleteByIndex(int index) {
    if (index > size) {
        cerr << "Указанный индекс превышает размер массива" << endl;
        return;
    }

    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
}

// Замена элемента по индексу
void Array::swapByIndex(string value, int index) {
    if (index > size) {
        cerr << "Указанный индекс превышает размер массива" << endl;
        return;
    }
    data[index] = value;
}

// Чтение массива
void Array::print() const {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << data[i];
        if (i < (size - 1)) {
            cout << " ";
        }
    }
    cout << "]" << endl;
}
