#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    float marks;

    Student() {}
    Student(int id, string name, int age, float marks) {
        this->id = id;
        this->name = name;
        this->age = age;
        this->marks = marks;
    }

    void display() const {
        cout << "ID: " << id << " | Name: " << name 
             << " | Age: " << age << " | Marks: " << marks << endl;
    }
};

#endif
