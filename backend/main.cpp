#include <iostream>
#include <fstream>
#include <sstream>
#include "bst.h"
#include "student.h"
using namespace std;

void loadData(BST &bst, const string &filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string rollStr, name, marksStr;
        getline(ss, rollStr, ',');
        getline(ss, name, ',');
        getline(ss, marksStr, ',');

        int roll = stoi(rollStr);
        float marks = stof(marksStr);

        Student s(roll, name, marks);
        bst.insert(s);
    }
    file.close();
}

int main() {
    BST bst;
    string filename = "students.csv";
    loadData(bst, filename);

    int choice;
    do {
        cout << "\n--- Student Record System (BST) ---\n";
        cout << "1. Add Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Display All Students (Inorder)\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int roll;
            string name;
            float marks;
            cout << "Enter roll no: ";
            cin >> roll;
            cout << "Enter name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter marks: ";
            cin >> marks;
            Student s(roll, name, marks);
            bst.insert(s);
            cout << "Student added!\n";
        } 
        else if (choice == 2) {
            int roll;
            cout << "Enter roll no to delete: ";
            cin >> roll;
            bst.remove(roll);
            cout << "Student deleted (if existed)!\n";
        } 
        else if (choice == 3) {
            cout << "\nStudent List (Sorted by Roll):\n";
            bst.display();
        }

    } while (choice != 4);

    cout << "Exiting program...\n";
    return 0;
}
