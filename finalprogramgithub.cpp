#include <iostream>
#include <string>
using namespace std;


// Lab 10 - Base Classes for Multiple Inheritance

class PersonalInfo {
protected:
    string name;
    int age;
public:
    void setPersonal() {        // Interactive input
        cout << "Enter name: "; cin >> name;
        cout << "Enter age: "; cin >> age;
    }
    void showPersonal() {       // Display personal info
        cout << "Name: " << name << "\nAge: " << age << endl;
    }
};

class AcademicInfo {
protected:
    string course;
    float percentage;
public:
    void setAcademic() {
        cout << "Enter course: "; cin >> course;
        cout << "Enter percentage: "; cin >> percentage;
    }
    void showAcademic() {
        cout << "Course: " << course << "\nPercentage: " << percentage << "%" << endl;
    }
};

class Attendance {
protected:
    int daysPresent;
public:
    void setAttendance() {
        cout << "Enter days present: "; cin >> daysPresent;
    }
    void showAttendance() {
        cout << "Days Present: " << daysPresent << endl;
    }
};


// Lab 1,2,3,4,5,6,7,8 - Student Class

class Student : public PersonalInfo, public AcademicInfo, public Attendance {
    int rollNo;
    int marks[3];
    static int totalStudents;  // Lab 5 - Static member
public:
    // Lab 4 - Constructors (default and parameterized)
    Student() { rollNo = 0; for(int i=0;i<3;i++) marks[i]=0; totalStudents++; }
    Student(int r, string n, int a, string c, float p, int d, int m1, int m2, int m3) {
        rollNo = r; name = n; age = a; course = c; percentage = p; daysPresent = d;
        marks[0] = m1; marks[1] = m2; marks[2] = m3; totalStudents++;
    }

    // Lab 5 - Static Function
    static void showCount() { cout << "Total students: " << totalStudents << endl; }

    // Lab 3 - Friend Function
    friend void checkMarks(Student s);

    // Lab 7 - Unary Operator Overload for Promotion
    Student operator++() {
        if (percentage >= 40 && percentage < 100) {
            cout << name << " promoted to next year!\n";
        } else if (percentage < 40) {
            cout << name << " not promoted.\n";
        } else {
            cout << name << " already has 100%.\n";
        }
        return *this;
    }

    // Lab 8 - Binary Operator Overload to Combine Students
    Student operator+(Student s) {
        Student temp;
        temp.name = name + " & " + s.name;
        temp.rollNo = rollNo + s.rollNo;
        for (int i = 0; i < 3; i++) temp.marks[i] = marks[i] + s.marks[i];
        temp.percentage = (percentage + s.percentage)/2;
        temp.course = course + "/" + s.course;
        temp.daysPresent = daysPresent + s.daysPresent;
        return temp;
    }

    // Lab 6 - Function Overloading for Display
    void display() { // Basic
        cout << "\nRoll No: " << rollNo; showPersonal(); showAcademic(); showAttendance();
        cout << "Marks: " << marks[0] << ", " << marks[1] << ", " << marks[2] << endl;
    }

    void display(string extraInfo) { // With extra info
        cout << "\nRoll No: " << rollNo << " | " << extraInfo << endl;
        showPersonal(); showAcademic(); showAttendance();
        cout << "Marks: " << marks[0] << ", " << marks[1] << ", " << marks[2] << endl;
    }

    // Input student details interactively
    void input() {
        cout << "Enter Roll Number: "; cin >> rollNo;
        setPersonal();    // Lab 10
        setAcademic();    // Lab 10
        setAttendance();  // Lab 10
        cout << "Enter marks for 3 subjects: ";
        for(int i=0;i<3;i++) cin >> marks[i];
        percentage = (marks[0] + marks[1] + marks[2])/3.0;
    }
};
int Student::totalStudents = 0;


// Lab 3 - Friend Function Definition

void checkMarks(Student s) {
    cout << s.name << "'s marks are: ";
    for(int i=0;i<3;i++) cout << s.marks[i] << " ";
    cout << "\nPercentage: " << s.percentage << "%" << endl;
}


// Main Menu Program

int main() {
    const int MAX_STUDENTS = 50;
    Student students[MAX_STUDENTS];
    int studentCount = 0;

    int choice;
    do {
        cout << "\n=== Student Management Menu ===\n";
        cout << "1. Add New Student\n";                // Lab 1,4,10
        cout << "2. Display All Students\n";          // Lab 1,6,10
        cout << "3. Check Student Marks\n";           // Lab 3
        cout << "4. Promotion Check\n";              // Lab 7
        cout << "5. Combine Two Students\n";          // Lab 8
        cout << "6. Show Total Students\n";           // Lab 5
        cout << "7. Exit\n";
        cout << "Enter your choice: "; cin >> choice;

        switch(choice) {
            case 1: // Add new student
                if(studentCount < MAX_STUDENTS) {
                    students[studentCount].input();
                    studentCount++;
                } else {
                    cout << "Student limit reached!\n";
                }
                break;

            case 2: // Display all students
                for(int i=0;i<studentCount;i++) students[i].display();
                break;

            case 3: { // Check marks
                int r;
                cout << "Enter student index (0-" << studentCount-1 << "): "; cin >> r;
                if(r>=0 && r<studentCount) checkMarks(students[r]);
                else cout << "Invalid index!\n";
                break;
            }

            case 4: { // Promotion
                int r;
                cout << "Enter student index (0-" << studentCount-1 << "): "; cin >> r;
                if(r>=0 && r<studentCount) ++students[r];
                else cout << "Invalid index!\n";
                break;
            }

            case 5: { // Combine students
                int a,b;
                cout << "Enter two student indices to combine: "; cin >> a >> b;
                if(a>=0 && a<studentCount && b>=0 && b<studentCount) {
                    Student combined = students[a] + students[b];
                    combined.display("Combined Student");
                } else cout << "Invalid indices!\n";
                break;
            }

            case 6: // Show total students
                Student::showCount();
                break;

            case 7:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 7);

    return 0;
}