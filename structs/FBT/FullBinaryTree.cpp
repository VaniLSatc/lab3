#include <iostream>
#include "FullBinaryTree.h"

#include <queue>

using namespace std;

// Поиск элемента в дереве
TNode* Tree::searchElement(TNode* TNode, int val) const {
    if (!TNode) return nullptr;
    if (TNode->val == val) return TNode;

    auto leftSearch = searchElement(TNode->left, val);
    if (leftSearch) return leftSearch;

    return searchElement(TNode->right, val);
}

// Добавление узла в дерево
void Tree::insertNode(int val) {
    TNode* newNode = new TNode(val);

    if (!root) {
        root = newNode;
        return;
    }

    TNode* curr = root;
    while (curr) {
        if (val > curr->val) {
            if (curr->right) {
                curr = curr->right;
            } else {
                curr->right = newNode;
                return;
            }
        } else if (val < curr->val) {
            if (curr->left) {
                curr = curr->left;
            } else {
                curr->left = newNode;
                return;
            }
        } else {
            delete newNode;
            return;
        }
    }
}

// Поиска узла в дереве
bool Tree::searchNode(int val) const {
    auto foundNode = searchElement(root, val);
    if (foundNode) {
        return true;
    }
    return false;
}

// Проверка на Full Binary Tree (вспомогательная функция)
bool Tree::FullBinaryCheck(TNode* node) const {
    if (!node) return true;
    if (!node->left && !node->right) return true;

    if (node->left && node->right) {
        return FullBinaryCheck(node->left) && FullBinaryCheck(node->right);
    }
    return false;
}

// Проверка на Full Binary Tree
bool Tree::isFullBinary() const {
    if (FullBinaryCheck(root)) {
        return true;
    }
    return false;
}

// Обход дерева Preorder
void Tree::PreorderTraverse(TNode* TNode) const {
    if (!TNode) return;
    cout << TNode->val << " ";
    PreorderTraverse(TNode->left);
    PreorderTraverse(TNode->right);
}

// Обход дерева Inorder
void Tree::InorderTraverse(TNode* TNode) const {
    if (!TNode) return;
    InorderTraverse(TNode->left);
    cout << TNode->val << " ";
    InorderTraverse(TNode->right);
}

// Обход дерева Postorder
void Tree::PostorderTraverse(TNode* TNode) const {
    if (!TNode) return;
    PostorderTraverse(TNode->left);
    PostorderTraverse(TNode->right);
    cout << TNode->val << " ";
}

void Tree::preOrder() const {
    PreorderTraverse(root);
    cout << endl;
}

void Tree::inOrder() const {
    InorderTraverse(root);
    cout << endl;
}

void Tree::postOrder() const{
    PostorderTraverse(root);
    cout << endl;
}


// Удаление дерева
void deleteTree(TNode* node) {
    if (node) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}
