#ifndef BST_H
#define BST_H

#include "student.h"

struct Node {
    Student data;
    Node* left;
    Node* right;
    Node(Student s) : data(s), left(nullptr), right(nullptr) {}
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, Student s) {
        if (!node) return new Node(s);
        if (s.id < node->data.id)
            node->left = insert(node->left, s);
        else if (s.id > node->data.id)
            node->right = insert(node->right, s);
        return node;
    }

    Node* search(Node* node, int id) {
        if (!node || node->data.id == id) return node;
        if (id < node->data.id) return search(node->left, id);
        return search(node->right, id);
    }

    void inorder(Node* node) {
        if (!node) return;
        inorder(node->left);
        node->data.display();
        inorder(node->right);
    }

    Node* findMin(Node* node) {
        while (node->left) node = node->left;
        return node;
    }

    Node* remove(Node* node, int id) {
        if (!node) return node;
        if (id < node->data.id)
            node->left = remove(node->left, id);
        else if (id > node->data.id)
            node->right = remove(node->right, id);
        else {
            if (!node->left) return node->right;
            else if (!node->right) return node->left;
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data.id);
        }
        return node;
    }

public:
    BST() : root(nullptr) {}

    void insert(Student s) { root = insert(root, s); }

    void search(int id) {
        Node* res = search(root, id);
        if (res)
            res->data.display();
        else
            cout << "Student not found!\n";
    }

    void remove(int id) { root = remove(root, id); }

    void display() {
        cout << "\n--- Student Records (Inorder) ---\n";
        inorder(root);
    }

    Node* getRoot() { return root; }
};

#endif
