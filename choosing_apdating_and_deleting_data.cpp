#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>

using namespace std;

// Student Object
class Student {
public:
    string rollNumber;
    string name;
    int age;

    Student() {}

    Student(string r, string n, int a) {
        rollNumber = r;
        name = n;
        age = a;
    }
};

// Load students from file
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file("student.txt");

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string roll, name, ageStr;

        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, ageStr, ',');

        students.push_back(Student(roll, name, stoi(ageStr)));
    }

    file.close();
    return students;
}

// Save students to file
void saveStudents(vector<Student>& students) {
    ofstream file("student.txt");

    for (Student s : students) {
        file << s.rollNumber << ","
             << s.name << ","
             << s.age << endl;
    }

    file.close();
}

// Display all students
void displayStudents() {
    vector<Student> students = loadStudents();

    cout << "\n--- STUDENT LIST ---\n";

    for (Student s : students) {
        cout << "Roll Number: " << s.rollNumber
             << ", Name: " << s.name
             << ", Age: " << s.age << endl;
    }
}

// Search student
void searchStudent() {
    string roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    vector<Student> students = loadStudents();

    bool found = false;

    for (Student s : students) {
        if (s.rollNumber == roll) {
            cout << "\nStudent Found\n";
            cout << "Roll Number: " << s.rollNumber << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Student not found\n";
    }
}

// Update student
void updateStudent() {
    string roll;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    vector<Student> students = loadStudents();

    bool found = false;

    for (Student &s : students) {
        if (s.rollNumber == roll) {

            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            found = true;
            break;
        }
    }

    if (found) {
        saveStudents(students);
        cout << "Student Updated Successfully\n";
    } else {
        cout << "Student not found\n";
    }
}

// Delete student
void deleteStudent() {
    string roll;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    vector<Student> students = loadStudents();
    vector<Student> updatedList;

    bool found = false;

    for (Student s : students) {
        if (s.rollNumber == roll) {
            found = true;
        } else {
            updatedList.push_back(s);
        }
    }

    if (found) {
        saveStudents(updatedList);
        cout << "Student Deleted Successfully\n";
    } else {
        cout << "Student not found\n";
    }
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayStudents();
                break;

            case 2:
                searchStudent();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "Program Closed.\n";
                break;

            default:
                cout << "Invalid Choice\n";
        }

    } while (choice != 5);

    return 0;
}