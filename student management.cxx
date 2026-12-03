
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string course;
};

void addStudent() {
    Student s;
    Student temp;
    bool found = false;

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    ifstream check("students.txt");

    while (check >> temp.id) {
        check.ignore();
        getline(check, temp.name, '|');
        check >> temp.age;
        check.ignore();
        getline(check, temp.course);

        if (temp.id == s.id) {
            found = true;
        }
    }
    check.close();

    if (found) {
        cout << "\nStudent ID already exists!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore();

    cout << "Enter Course: ";
    getline(cin, s.course);

    ofstream file("students.txt", ios::app);

    file << s.id << endl;
    file << s.name << "|" << s.age << "|" << s.course << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");
    Student s;

    cout << "\n--- Student Records ---\n";

    bool found = false;

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        cout << "\nID: " << s.id;
        cout << "\nName: " << s.name;
        cout << "\nAge: " << s.age;
        cout << "\nCourse: " << s.course << endl;

        found = true;
    }

    if (!found) {
        cout << "No Records Found!\n";
    }

    file.close();
}

void updateStudent() {
    int id;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == id) {
            found = true;

            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);
        }

        temp << s.id << endl;
        temp << s.name << "|" << s.age << "|"
             << s.course << endl;
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) {
        cout << "\nStudent Updated Successfully!\n";
    } else {
        cout << "\nStudent Not Found!\n";
    }
}

void deleteStudent() {
    int id;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> id;

    ifstream file("students.txt");
    ofstream temp("temp.txt");

    while (file >> s.id) {
        file.ignore();
        getline(file, s.name, '|');
        file >> s.age;
        file.ignore();
        getline(file, s.course);

        if (s.id == id) {
            found = true;
        } else {
            temp << s.id << endl;
            temp << s.name << "|" << s.age << "|"
                 << s.course << endl;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found) {
        cout << "\nStudent Deleted Successfully!\n";
    } else {
        cout << "\nStudent Not Found!\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}
