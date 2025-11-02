#include <iostream>
#include <fstream>
#include "student.h"
#include "bst.h"
using namespace std;

void saveToFile(Node* node, ofstream& out) {
    if (!node) return;
    out << node->data.id << "," << node->data.name << ","
        << node->data.age << "," << node->data.marks << endl;
    saveToFile(node->left, out);
    saveToFile(node->right, out);
}

void loadFromFile(BST& tree) {
    ifstream in("../data/students.txt");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        int id, age;
        float marks;
        string name;
        size_t pos1 = line.find(',');
        size_t pos2 = line.find(',', pos1 + 1);
        size_t pos3 = line.find(',', pos2 + 1);
        id = stoi(line.substr(0, pos1));
        name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        age = stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
        marks = stof(line.substr(pos3 + 1));
        tree.insert(Student(id, name, age, marks));
    }
    in.close();
}

void saveAll(BST& tree) {
    ofstream out("../data/students.txt");
    if (!out) {
        cout << "Error: Unable to open file for writing!\n";
        return;
    }
    saveToFile(tree.getRoot(), out);
    out.close();
}
