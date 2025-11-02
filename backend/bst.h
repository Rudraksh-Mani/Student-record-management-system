#ifndef BST_H
#define BST_H

#include "student.h"
#include <iostream>
using namespace std;

class BSTNode {
public:
    Student data;
    BSTNode *left;
    BSTNode *right;

    BSTNode(Student s) : data(s), left(nullptr), right(nullptr) {}
};

class BST {
private:
    BSTNode *root;

    BSTNode* insert(BSTNode* node, Student s) {
        if (!node) return new BSTNode(s);
        if (s < node->data)
            node->left = insert(node->left, s);
        else if (s > node->data)
            node->right = insert(node->right, s);
        return node;
    }

    BSTNode* findMin(BSTNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    BSTNode* remove(BSTNode* node, int roll) {
        if (!node) return nullptr;

        if (roll < node->data.roll)
            node->left = remove(node->left, roll);
        else if (roll > node->data.roll)
            node->right = remove(node->right, roll);
        else {
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            } else {
                BSTNode* temp = findMin(node->right);
                node->data = temp->data;
                node->right = remove(node->right, temp->data.roll);
            }
        }
        return node;
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        node->data.display();
        inorder(node->right);
    }

public:
    BST() : root(nullptr) {}

    void insert(Student s) { root = insert(root, s); }
    void remove(int roll) { root = remove(root, roll); }
    void display() { inorder(root); }
};

#endif
