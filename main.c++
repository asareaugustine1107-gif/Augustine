#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

/* ================= STUDENT CLASS ================= */
class Student {
public:
    string indexNumber;
    string name;

    Student() {}
    Student(string idx, string nm) {
        indexNumber = idx;
        name = nm;
    }
};

/* ================= GLOBAL STORAGE ================= */
vector<Student> students;

/* ================= FILE FUNCTIONS ================= */
void saveStudents() {
    ofstream file("students.txt");

    for (auto s : students) {
        file << s.indexNumber << "," << s.name << endl;
    }

    file.close();
}

void loadStudents() {
    ifstream file("students.txt");
    string idx, name;

    while (getline(file, idx, ',')) {
        getline(file, name);
        students.push_back(Student(idx, name));
    }

    file.close();
}

/* ================= STUDENT MANAGEMENT ================= */
void registerStudent() {
    string idx, name;

    cout << "\nEnter Index Number: ";
    cin >> idx;
    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, name);

    students.push_back(Student(idx, name));
    saveStudents();

    cout << "Student registered successfully.\n";
}

void viewStudents() {
    cout << "\n--- Registered Students ---\n";

    for (auto s : students) {
        cout << s.indexNumber << " - " << s.name << endl;
    }
}

void searchStudent() {
    string idx;
    cout << "Enter Index Number to search: ";
    cin >> idx;

    for (auto s : students) {
        if (s.indexNumber == idx) {
            cout << "Found: " << s.name << endl;
            return;
        }
    }

    cout << "Student not found.\n";
}

/* ================= ATTENDANCE ================= */
void createSession() {
    string courseCode, date, filename;

    cout << "Enter Course Code: ";
    cin >> courseCode;

    cout << "Enter Date (YYYY_MM_DD): ";
    cin >> date;

    filename = "session_" + courseCode + "_" + date + ".txt";

    ofstream file(filename);

    for (auto s : students) {
        file << s.indexNumber << "," << s.name << ",Absent\n";
    }

    file.close();

    cout << "Session created successfully.\n";
}

void markAttendance() {
    string filename;
    cout << "Enter session filename: ";
    cin >> filename;

    ifstream file(filename);
    vector<string> records;
    string line;

    while (getline(file, line)) {
        records.push_back(line);
    }
    file.close();

    ofstream outFile(filename);

    string status;
    for (auto rec : records) {
        string idx = rec.substr(0, rec.find(','));

        cout << "\n" << rec << endl;
        cout << "Enter status (Present/Late/Absent): ";
        cin >> status;

        size_t pos = rec.rfind(',');
        rec = rec.substr(0, pos + 1) + status;

        outFile << rec << endl;
    }

    outFile.close();
    cout << "Attendance updated.\n";
}

void attendanceReport() {
    string filename;
    cout << "Enter session filename: ";
    cin >> filename;

    ifstream file(filename);
    string line;

    int present = 0, absent = 0, late = 0;

    cout << "\n--- Attendance List ---\n";

    while (getline(file, line)) {
        cout << line << endl;

        if (line.find("Present") != string::npos)
            present++;
        else if (line.find("Late") != string::npos)
            late++;
        else
            absent++;
    }

    file.close();

    cout << "\nSummary:\n";
    cout << "Present: " << present << endl;
    cout << "Late: " << late << endl;
    cout << "Absent: " << absent << endl;
}

/* ================= MAIN MENU ================= */
int main() {
    loadStudents();

    int choice;

    do {
        cout << "\n===== DIGITAL ATTENDANCE SYSTEM =====\n";
        cout << "1. Register Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Create Attendance Session\n";
        cout << "5. Mark Attendance\n";
        cout << "6. Attendance Report\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: registerStudent(); break;
        case 2: viewStudents(); break;
        case 3: searchStudent(); break;
        case 4: createSession(); break;
        case 5: markAttendance(); break;
        case 6: attendanceReport(); break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}