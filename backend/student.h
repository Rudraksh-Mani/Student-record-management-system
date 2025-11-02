#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    int roll;
    string name;
    float marks;

    Student() : roll(0), name(""), marks(0.0) {}
    Student(int r, string n, float m) : roll(r), name(n), marks(m) {}

    void display() const {
        cout << "Roll No: " << roll
             << ", Name: " << name
             << ", Marks: " << marks << endl;
    }

    bool operator<(const Student &other) const { return roll < other.roll; }
    bool operator>(const Student &other) const { return roll > other.roll; }
    bool operator==(const Student &other) const { return roll == other.roll; }
};

#endif
