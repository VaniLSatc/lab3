#pragma once

#include <string>
#include <vector>

using namespace std;

struct SNode {
    string val;
    SNode* next;
    SNode(string x): val(x), next(nullptr) {}
};


class Stack {
    SNode* head;
    int size;

public:
    Stack(): head(nullptr), size(10) {}
    Stack(int s): head(nullptr), size(s) {}

    void push(string);
    string pop();
    string top() const;
    void print() const;
};