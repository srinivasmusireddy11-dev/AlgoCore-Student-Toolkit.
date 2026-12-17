#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <cmath>
using namespace std;

struct Student {
    string name;
    int roll;
    double marks;
};

bool addStudent(vector<Student>& students) {
    Student s;
    string input;
    cout << "\nEnter student name: ";
    if (!getline(cin, s.name)) return false;
    if (s.name.empty()) {
        cout << "Name cannot be empty!\n";
        return true;
    }
    cout << "Enter roll number: ";
    if (!getline(cin, input)) return false;
    stringstream rollInput(input);
    char extra;
    if (!(rollInput >> s.roll) || (rollInput >> extra) || s.roll <= 0) {
        cout << "Invalid roll number!\n";
        return true;
    }
    for (const Student& student : students) {
        if (student.roll == s.roll) {
            cout << "Roll number already exists!\n";
            return true;
        }
    }
    cout << "Enter marks (0-100): ";
    if (!getline(cin, input)) return false;
    stringstream marksInput(input);
    if (!(marksInput >> s.marks) || (marksInput >> extra) || !isfinite(s.marks) || s.marks < 0 || s.marks > 100) {
        cout << "Invalid marks!\n";
        return true;
    }
    students.push_back(s);
    cout << "\nStudent added successfully!\n";
    return true;
}

void printAll(const vector<Student>& students) {
    cout << "\n========== STUDENT RECORDS ==========\n";
    if (students.empty()) {
        cout << "No student records found.\n";
        return;
    }
    cout << left << setw(25) << "Name" << setw(15) << "Roll Number" << setw(10) << "Marks" << "\n";
    cout << string(50, '-') << "\n";
    for (const Student& s : students) {
        cout << left << setw(25) << s.name << setw(15) << s.roll << fixed << setprecision(2) << s.marks << "\n";
    }
}

int main() {
    vector<Student> students;
    int choice;
    cout << "====================================\n";
    cout << "          AlgoCore TOOLKIT\n";
    cout << "     Student Record Management\n";
    cout << "====================================\n";
    while (true) {
        cout << "\n1. Add Student\n";
        cout << "2. Show All Students\n";
        cout << "3. Quit\n";
        cout << "\nEnter your choice: ";
        string input;
        if (!getline(cin, input)) break;
        stringstream choiceInput(input);
        char extra;
        if (!(choiceInput >> choice) || (choiceInput >> extra)) {
            cout << "Invalid choice! Try again.\n";
            continue;
        }
        switch (choice) {
            case 1:
                if (!addStudent(students)) return 0;
                break;
            case 2:
                printAll(students);
                break;
            case 3:
                cout << "Thank you for using AlgoCore!\n";
                return 0;
            default:
                cout << "Please enter 1, 2 or 3.\n";
        }
    }
    return 0;
}