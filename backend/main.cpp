#include <bits/stdc++.h>
using namespace std;

struct Student {
    string roll, name, dept;
    float marks;
};

vector<Student> loadData() {
    vector<Student> v;
    ifstream fin("backend/students.csv");
    string line;
    while (getline(fin, line)) {
        stringstream ss(line);
        Student s;
        getline(ss, s.roll, ',');
        getline(ss, s.name, ',');
        getline(ss, s.dept, ',');
        ss >> s.marks;
        if (!s.roll.empty()) v.push_back(s);
    }
    return v;
}

void saveData(const vector<Student>& v) {
    ofstream fout("backend/students.csv");
    for (auto& s : v)
        fout << s.roll << "," << s.name << "," << s.dept << "," << s.marks << "\n";
}

void printJSON(const vector<Student>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << "{\"roll\":\"" << v[i].roll << "\","
             << "\"name\":\"" << v[i].name << "\","
             << "\"dept\":\"" << v[i].dept << "\","
             << "\"marks\":" << v[i].marks << "}";
        if (i + 1 < v.size()) cout << ",";
    }
    cout << "]";
}

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<Student> students = loadData();

    if (argc > 1) {
        string cmd = argv[1];

        if (cmd == "add" && argc == 6) {
            Student s{argv[2], argv[3], argv[4], stof(argv[5])};
            auto it = find_if(students.begin(), students.end(), [&](auto& x){ return x.roll == s.roll; });
            if (it != students.end()) *it = s;
            else students.push_back(s);
            saveData(students);
            cout << "{\"status\":\"ok\"}";
        } 
        else if (cmd == "delete" && argc == 3) {
            string roll = argv[2];
            students.erase(remove_if(students.begin(), students.end(), [&](auto& s){ return s.roll == roll; }), students.end());
            saveData(students);
            cout << "{\"status\":\"ok\"}";
        } 
        else if (cmd == "list") {
            printJSON(students);
        } 
        else if (cmd == "top5") {
            sort(students.begin(), students.end(), [](auto& a, auto& b){ return a.marks > b.marks; });
            if (students.size() > 5) students.resize(5);
            printJSON(students);
        }
    }

    return 0;
}
