
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstdio>
using namespace std;

struct Student {
    int roll;
    string name;
    int age;
    string course;
    float marks;
};

// Read one student record
bool readStudent(ifstream &file, Student &s) {
    if (!(file >> s.roll)) {
        return false;
    }

    file.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(file, s.name);

    if (!(file >> s.age)) return false;

    file.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(file, s.course);

    if (!(file >> s.marks)) return false;

    file.ignore(numeric_limits<streamsize>::max(), '\n');

    return true;
}

// Write one student record
void writeStudent(ofstream &file, const Student &s) {
    file << s.roll << '\n';
    file << s.name << '\n';
    file << s.age << '\n';
    file << s.course << '\n';
    file << s.marks << '\n';
}

// Add Student
void addStudent() {
    Student s;
    Student existing;
    ifstream check("students.txt");

    cout << "\nEnter Roll Number: ";
    if (!(cin >> s.roll)) {
        cout << "Invalid roll number!" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    while (readStudent(check, existing)) {
        if (existing.roll == s.roll) {
            cout << "\nRoll Number already exists!" << endl;
            check.close();
            return;
        }
    }
    check.close();

    cout << "Enter Student Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Course: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, s.course);

    cout << "Enter Marks: ";
    cin >> s.marks;

    ofstream file("students.txt", ios::app);

    if (!file) {
        cout << "File could not be opened!" << endl;
        return;
    }

    writeStudent(file, s);
    file.close();

    cout << "\nStudent Added Successfully!" << endl;
}

// Display Students
void displayStudents() {
    ifstream file("students.txt");
    Student s;
    bool found = false;

    if (!file) {
        cout << "\nNo student records found!" << endl;
        return;
    }

    cout << "\n===== ALL STUDENT RECORDS =====\n";

    while (readStudent(file, s)) {
        cout << "\nRoll Number: " << s.roll << endl;
        cout << "Name: " << s.name << endl;
        cout << "Age: " << s.age << endl;
        cout << "Course: " << s.course << endl;
        cout << "Marks: " << s.marks << endl;
        cout << "--------------------------" << endl;

        found = true;
    }

    if (!found) {
        cout << "No student records found!" << endl;
    }

    file.close();
}

// Search Student
void searchStudent() {
    ifstream file("students.txt");
    Student s;
    int searchRoll;
    bool found = false;

    if (!file) {
        cout << "\nNo student records found!" << endl;
        return;
    }

    cout << "\nEnter Roll Number to Search: ";
    cin >> searchRoll;

    while (readStudent(file, s)) {
        if (s.roll == searchRoll) {
            cout << "\n===== STUDENT FOUND =====" << endl;
            cout << "Roll Number: " << s.roll << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Course: " << s.course << endl;
            cout << "Marks: " << s.marks << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent Not Found!" << endl;
    }

    file.close();
}

// Update Student
void updateStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "\nFile could not be opened!" << endl;
        return;
    }

    Student s;
    int searchRoll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> searchRoll;

    while (readStudent(file, s)) {
        if (s.roll == searchRoll) {
            cout << "\nStudent Found! Enter New Details.\n";

            cout << "Enter New Name: ";
            getline(cin >> ws, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Course: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, s.course);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            found = true;
        }

        writeStudent(temp, s);
    }

    file.close();
    temp.close();

    if (found) {
        if (remove("students.txt") == 0 &&
            rename("temp.txt", "students.txt") == 0) {
            cout << "\nStudent Updated Successfully!" << endl;
        } else {
            cout << "\nError saving updated records!" << endl;
        }
    } else {
        remove("temp.txt");
        cout << "\nStudent Not Found!" << endl;
    }
}

// Delete Student
void deleteStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "\nFile could not be opened!" << endl;
        return;
    }

    Student s;
    int deleteRoll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> deleteRoll;

    while (readStudent(file, s)) {
        if (s.roll == deleteRoll) {
            found = true;
            continue;
        }

        writeStudent(temp, s);
    }

    file.close();
    temp.close();

    if (found) {
        if (remove("students.txt") == 0 &&
            rename("temp.txt", "students.txt") == 0) {
            cout << "\nStudent Deleted Successfully!" << endl;
        } else {
            cout << "\nError saving changes!" << endl;
        }
    } else {
        remove("temp.txt");
        cout << "\nStudent Not Found!" << endl;
    }
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n==================================" << endl;
        cout << "     STUDENT MANAGEMENT SYSTEM" << endl;
        cout << "==================================" << endl;

        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\n\nEnter your choice: ";

        if (!(cin >> choice)) {
            cout << "\nInvalid input!" << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You! Exiting Program." << endl;
                break;

            default:
                cout << "\nInvalid Choice!" << endl;
        }

    } while (choice != 6);

    return 0;
}
