/*
 * ============================================================
 *         STUDENT MANAGEMENT SYSTEM
 *         Language  : C++
 *         Storage   : File Handling (students.dat)
 *         Features  : Add / Display / Search /
 *                     Update / Delete / Exit
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>
#include <vector>
#include <algorithm>

using namespace std;

// ─────────────────────────────────────────────
//  DATA MODEL
// ─────────────────────────────────────────────
struct Student {
    int    id;
    char   name[50];
    char   department[30];
    float  gpa;
    int    year;          // 1 – 4
};

const string FILE_NAME = "students.dat";

// ─────────────────────────────────────────────
//  UTILITY HELPERS
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\n  Press ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printLine(char ch = '-', int width = 60) {
    cout << string(width, ch) << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    printLine('=');
    cout << setw(35 + title.size() / 2) << title << "\n";
    printLine('=');
}

void printStudentRow(const Student& s) {
    cout << "  " << left
         << setw(6)  << s.id
         << setw(22) << s.name
         << setw(16) << s.department
         << setw(6)  << s.year
         << fixed << setprecision(2) << s.gpa << "\n";
}

void printTableHeader() {
    printLine();
    cout << "  " << left
         << setw(6)  << "ID"
         << setw(22) << "Name"
         << setw(16) << "Department"
         << setw(6)  << "Year"
         << "GPA\n";
    printLine();
}

// ─────────────────────────────────────────────
//  FILE OPERATIONS – load / save all records
// ─────────────────────────────────────────────
vector<Student> loadAll() {
    vector<Student> list;
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) return list;          // file not yet created → empty list
    Student s;
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(s)))
        list.push_back(s);
    fin.close();
    return list;
}

void saveAll(const vector<Student>& list) {
    ofstream fout(FILE_NAME, ios::binary | ios::trunc);
    for (const auto& s : list)
        fout.write(reinterpret_cast<const char*>(&s), sizeof(s));
    fout.close();
}

// Check if an ID already exists
bool idExists(const vector<Student>& list, int id) {
    for (const auto& s : list)
        if (s.id == id) return true;
    return false;
}

// ─────────────────────────────────────────────
//  FEATURE 1 – ADD STUDENT
// ─────────────────────────────────────────────
void addStudent() {
    printHeader("  ADD NEW STUDENT");

    vector<Student> list = loadAll();
    Student s;

    // ── ID ──
    while (true) {
        cout << "  Enter Student ID (positive integer) : ";
        if (cin >> s.id && s.id > 0) {
            if (idExists(list, s.id)) {
                cout << "  [!] ID " << s.id << " already exists. Try another.\n";
            } else break;
        } else {
            cout << "  [!] Invalid input. Please enter a positive integer.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    cin.ignore();

    // ── Name ──
    cout << "  Enter Student Name                   : ";
    cin.getline(s.name, 50);

    // ── Department ──
    cout << "  Enter Department                     : ";
    cin.getline(s.department, 30);

    // ── Year ──
    while (true) {
        cout << "  Enter Year of Study (1-4)            : ";
        if (cin >> s.year && s.year >= 1 && s.year <= 4) break;
        cout << "  [!] Year must be between 1 and 4.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // ── GPA ──
    while (true) {
        cout << "  Enter GPA (0.0 – 10.0)               : ";
        if (cin >> s.gpa && s.gpa >= 0.0f && s.gpa <= 10.0f) break;
        cout << "  [!] GPA must be between 0.0 and 10.0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    list.push_back(s);
    saveAll(list);

    cout << "\n  [✓] Student record added successfully!\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  FEATURE 2 – DISPLAY ALL STUDENTS
// ─────────────────────────────────────────────
void displayAll() {
    printHeader("  ALL STUDENT RECORDS");

    vector<Student> list = loadAll();
    if (list.empty()) {
        cout << "\n  No records found. Please add students first.\n";
        pauseScreen();
        return;
    }

    printTableHeader();
    for (const auto& s : list)
        printStudentRow(s);

    printLine();
    cout << "  Total Records : " << list.size() << "\n";
    pauseScreen();
}

// ─────────────────────────────────────────────
//  FEATURE 3 – SEARCH STUDENT
// ─────────────────────────────────────────────
void searchStudent() {
    printHeader("  SEARCH STUDENT");

    int id;
    cout << "  Enter Student ID to search : ";
    cin >> id;

    vector<Student> list = loadAll();
    bool found = false;

    for (const auto& s : list) {
        if (s.id == id) {
            printTableHeader();
            printStudentRow(s);
            printLine();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\n  [!] No record found for ID " << id << ".\n";

    pauseScreen();
}

// ─────────────────────────────────────────────
//  FEATURE 4 – UPDATE STUDENT
// ─────────────────────────────────────────────
void updateStudent() {
    printHeader("  UPDATE STUDENT RECORD");

    int id;
    cout << "  Enter Student ID to update : ";
    cin >> id;
    cin.ignore();

    vector<Student> list = loadAll();
    bool found = false;

    for (auto& s : list) {
        if (s.id == id) {
            found = true;

            cout << "\n  Current Record :\n";
            printTableHeader();
            printStudentRow(s);
            printLine();

            cout << "\n  Enter new details (press ENTER to keep current value)\n\n";

            // ── Name ──
            string tmp;
            cout << "  Name [" << s.name << "] : ";
            getline(cin, tmp);
            if (!tmp.empty()) tmp.copy(s.name, 49), s.name[min((int)tmp.size(),49)] = '\0';

            // ── Department ──
            cout << "  Department [" << s.department << "] : ";
            getline(cin, tmp);
            if (!tmp.empty()) tmp.copy(s.department, 29), s.department[min((int)tmp.size(),29)] = '\0';

            // ── Year ──
            cout << "  Year [" << s.year << "] (1-4, or 0 to skip) : ";
            int yr; cin >> yr; cin.ignore();
            if (yr >= 1 && yr <= 4) s.year = yr;

            // ── GPA ──
            cout << "  GPA [" << fixed << setprecision(2) << s.gpa << "] (0-10, or -1 to skip) : ";
            float gpa; cin >> gpa; cin.ignore();
            if (gpa >= 0.0f && gpa <= 10.0f) s.gpa = gpa;

            break;
        }
    }

    if (found) {
        saveAll(list);
        cout << "\n  [✓] Record updated successfully!\n";
    } else {
        cout << "\n  [!] No record found for ID " << id << ".\n";
    }

    pauseScreen();
}

// ─────────────────────────────────────────────
//  FEATURE 5 – DELETE STUDENT
// ─────────────────────────────────────────────
void deleteStudent() {
    printHeader("  DELETE STUDENT RECORD");

    int id;
    cout << "  Enter Student ID to delete : ";
    cin >> id;

    vector<Student> list = loadAll();
    auto it = find_if(list.begin(), list.end(),
                      [id](const Student& s) { return s.id == id; });

    if (it == list.end()) {
        cout << "\n  [!] No record found for ID " << id << ".\n";
        pauseScreen();
        return;
    }

    cout << "\n  Record to be deleted :\n";
    printTableHeader();
    printStudentRow(*it);
    printLine();

    cout << "  Are you sure you want to delete this record? (y/n) : ";
    char confirm;
    cin >> confirm;

    if (tolower(confirm) == 'y') {
        list.erase(it);
        saveAll(list);
        cout << "\n  [✓] Record deleted successfully!\n";
    } else {
        cout << "\n  Deletion cancelled.\n";
    }

    pauseScreen();
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void showMenu() {
    printHeader("  STUDENT MANAGEMENT SYSTEM");
    cout << "\n"
         << "   1.  Add Student\n"
         << "   2.  Display All Students\n"
         << "   3.  Search Student by ID\n"
         << "   4.  Update Student Record\n"
         << "   5.  Delete Student Record\n"
         << "   6.  Exit\n"
         << "\n";
    printLine();
    cout << "  Enter your choice (1-6) : ";
}

// ─────────────────────────────────────────────
//  ENTRY POINT
// ─────────────────────────────────────────────
int main() {
    int choice;

    while (true) {
        showMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: addStudent();     break;
            case 2: displayAll();     break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 6:
                clearScreen();
                printLine('=');
                cout << "  Thank you for using Student Management System!\n";
                printLine('=');
                return 0;
            default:
                cout << "\n  [!] Invalid choice. Please enter a number between 1 and 6.\n";
                pauseScreen();
        }
    }
}
