#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

// ------------------ Base Class ------------------
class Student {
protected:
    int roll;
    string name;
    float marks[5];
    float total;
    float percentage;
    string grade;

public:
    Student() {
        total = 0;
        percentage = 0;
        grade = "";
    }

    // Input student details
    void input() {
        cout << "\nEnter Roll Number: ";
        cin >> roll;

        cout << "Enter Student Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter marks of 5 subjects:\n";
        for (int i = 0; i < 5; i++) {
            cout << "Subject " << i+1 << ": ";
            cin >> marks[i];
            while (marks[i] < 0 || marks[i] > 100) {
                cout << "Invalid! Enter again: ";
                cin >> marks[i];
            }
        }
        calculateResult();
    }

    // Calculate total, percentage & grade
    void calculateResult() {
        total = 0;
        for (int i = 0; i < 5; i++)
            total += marks[i];

        percentage = total / 5.0;

        if (percentage >= 90) grade = "A+";
        else if (percentage >= 80) grade = "A";
        else if (percentage >= 70) grade = "B";
        else if (percentage >= 60) grade = "C";
        else if (percentage >= 50) grade = "D";
        else grade = "Fail";
    }

    // Display student info
    void display() {
        cout << "\n-------------------------------------------\n";
        cout << "Roll No     : " << roll << endl;
        cout << "Name        : " << name << endl;
        cout << "Total Marks : " << total << endl;
        cout << "Percentage  : " << percentage << "%" << endl;
        cout << "Grade       : " << grade << endl;
        cout << "-------------------------------------------\n";
    }

    int getRoll() {
        return roll;
    }
};

// ------------------ File Handling Class ------------------
class StudentFile : public Student {
public:
    // Save new record
    void saveToFile() {
        fstream file;
        file.open("student.txt", ios::app);

        file << roll << " " << name << " ";
        for (int i = 0; i < 5; i++) file << marks[i] << " ";
        file << total << " " << percentage << " " << grade << "\n";

        file.close();
        cout << "\nRecord Saved Successfully!\n";
    }

    // Display all records
    void showAll() {
        fstream file("student.txt", ios::in);
        if (!file) {
            cout << "No Records Found!\n";
            return;
        }
        int r; string n; float m[5], t, p; string g;

        cout << "\n====== All Student Records ======\n";
        while (file >> r >> n >> m[0] >> m[1] >> m[2] >> m[3] >> m[4] >> t >> p >> g) {
            cout << "\nRoll: " << r;
            cout << "\nName: " << n;
            cout << "\nPercentage: " << p << "%";
            cout << "\nGrade: " << g;
            cout << "\n-------------------------------";
        }
        file.close();
    }

    // Search by roll number
    void searchRecord(int rno) {
        fstream file("student.txt", ios::in);
        int r; string n; float m[5], t, p; string g;
        bool found = false;

        while (file >> r >> n >> m[0] >> m[1] >> m[2] >> m[3] >> m[4] >> t >> p >> g) {
            if (r == rno) {
                cout << "\nRecord Found!";
                cout << "\nRoll: " << r;
                cout << "\nName: " << n;
                cout << "\nPercentage: " << p;
                cout << "\nGrade: " << g << endl;
                found = true;
            }
        }
        file.close();
        if (!found) cout << "\nRecord Not Found!";
    }
};

// ------------------ Main Menu ------------------
int main() {
    StudentFile sf;
    int choice;

    do {
        cout << "\n========= Student Result Performance System =========\n";
        cout << "1. Add Student Record\n";
        cout << "2. Show All Records\n";
        cout << "3. Search Record\n";
        cout << "4. Exit\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                sf.input();
                sf.saveToFile();
                break;

            case 2:
                sf.showAll();
                break;

            case 3:
                int rno;
                cout << "Enter Roll Number to search: ";
                cin >> rno;
                sf.searchRecord(rno);
                break;

            case 4:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while(choice != 4);

    return 0;
}
