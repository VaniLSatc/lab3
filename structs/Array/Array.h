#pragma once

#include <string>
#include <vector>
#include <iostream>

using namespace std;

class Array {
    string* data;
    int size;
    int capacity;

    void doubleCapacity();
    int find(string) const;
    void clearArray();

public:
    Array(): size(0), capacity(10) {
        data = new string[capacity];
    }
    Array(int cap): size(0), capacity(cap) {
        data = new string[capacity];
    }

    int getLength() const;
    void pushBack(string);
    void pushByIndex(string, int);
    string getByIndex(int) const;
    void deleteByIndex(int);
    void swapByIndex(string, int);
    void print() const;
};