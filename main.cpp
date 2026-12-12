// main.cpp
// Student Management System
// Data structures used: Linked List (students) + Stack (recycle bin / undo delete)
// Algorithms: Merge Sort, Linear Search, Top-N selection
//
// Build:  g++ -std=c++17 main.cpp -o sms
// Run:    ./sms        (Windows: sms.exe)

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "student.h"
#include "student_list.h"
#include "student_stack.h"

using namespace std;

const string DATA_FILE = "students.txt";

// Thrown when the input stream ends (Ctrl+D / Ctrl+Z or end of a test script)
struct InputEnded {};

// ===============================================================
//  Input helpers (every input is read as text, then validated)
// ===============================================================
static string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static bool parseInt(const string& s, int& out) {
    if (s.empty()) return false;
    try {
        size_t pos = 0;
        int v = stoi(s, &pos);
        if (pos != s.size()) return false;      // reject things like "12abc"
        out = v;
        return true;
    } catch (...) { return false; }
}

static bool parseDouble(const string& s, double& out) {
    if (s.empty()) return false;
    try {
        size_t pos = 0;
        double v = stod(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (...) { return false; }
}

static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) throw InputEnded();
    return trim(line);
}

static int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        int v;
        if (parseInt(readLine(prompt), v) && v >= lo && v <= hi) return v;
        cout << "  [!] Invalid input. Enter a whole number between "
             << lo << " and " << hi << ".\n";
    }
}

static double readGpa(const string& prompt) {
    while (true) {
        double v;
        if (parseDouble(readLine(prompt), v) && v >= 0.0 && v <= 4.0) return v;
        cout << "  [!] Invalid GPA. Enter a number between 0.0 and 4.0.\n";
    }
}

// Text that must not be empty and must not contain '|' (used as file separator)
static string readText(const string& prompt, const string& field) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty() && s.find('|') == string::npos) return s;
        cout << "  [!] " << field << " cannot be empty or contain the '|' character.\n";
    }
}

// Optional versions for the update menu: pressing Enter keeps the old value
static string readOptionalText(const string& prompt, const string& field, const string& oldValue) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) return oldValue;
        if (s.find('|') == string::npos) return s;
        cout << "  [!] " << field << " cannot contain the '|' character.\n";
    }
}

static double readOptionalGpa(const string& prompt, double oldValue) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty()) return oldValue;
        double v;
        if (parseDouble(s, v) && v >= 0.0 && v <= 4.0) return v;
        cout << "  [!] Invalid GPA. Enter a number between 0.0 and 4.0.\n";
    }
}

// ===============================================================
//  File persistence  (format: id|name|department|gpa)
// ===============================================================
static bool saveToFile(const StudentList& list, const string& filename) {
    ofstream out(filename);
    if (!out) return false;
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next) {
        out << cur->data.id << '|' << cur->data.name << '|'
            << cur->data.department << '|' << cur->data.gpa << '\n';
    }
    return true;
}

// returns the number of students loaded; 'skipped' counts corrupted lines
static int loadFromFile(StudentList& list, const string& filename, int& skipped) {
    skipped = 0;
    ifstream in(filename);
    if (!in) return 0;                           // first run: no file yet

    int loaded = 0;
    string line;
    while (getline(in, line)) {
        if (trim(line).empty()) continue;
        stringstream ss(line);
        string f[4];
        int fields = 0;
        while (fields < 4 && getline(ss, f[fields], '|')) ++fields;

        int id; double gpa;
        if (fields != 4 || !parseInt(f[0], id) || id <= 0 ||
            f[1].empty() || f[2].empty() ||
            !parseDouble(f[3], gpa) || gpa < 0.0 || gpa > 4.0 ||
            !list.addStudent(Student(id, f[1], f[2], gpa))) {
            ++skipped;
            continue;
        }
        ++loaded;
    }
    return loaded;
}

// ===============================================================
//  Menu actions (one function per feature)
// ===============================================================
static void printMenu(int students, int binSize) {
    cout << "\n===== STUDENT MANAGEMENT SYSTEM (" << students
         << " students | bin: " << binSize << ") =====\n"
         << " 1. Add student\n"
         << " 2. Delete student (by ID)\n"
         << " 3. Update student (by ID)\n"
         << " 4. Search by ID\n"
         << " 5. Search by name\n"
         << " 6. Display all students\n"
         << " 7. Sort students\n"
         << " 8. Show top N students (by GPA)\n"
         << " 9. Undo last delete (restore from bin)\n"
         << " 0. Save and exit\n"
         << "========================================\n";
}

static void addStudentAction(StudentList& list) {
    int id = readInt("  ID (positive number): ", 1, 999999999);
    if (list.findById(id) != nullptr) {
        cout << "  [!] A student with ID " << id << " already exists. Nothing added.\n";
        return;
    }
    string name = readText("  Name: ", "Name");
    string dept = readText("  Department: ", "Department");
    double gpa  = readGpa("  GPA (0.0 - 4.0): ");

    list.addStudent(Student(id, name, dept, gpa));
    cout << "  [OK] Student added.\n";
}

static void deleteStudentAction(StudentList& list, StudentStack& bin) {
    if (list.isEmpty()) {
        cout << "  [!] The list is empty. Nothing to delete.\n";
        return;
    }
    int id = readInt("  ID to delete: ", 1, 999999999);
    Student removed;
    if (list.removeById(id, removed)) {
        bin.push(removed);                       // keep it so it can be restored
        cout << "  [OK] Deleted " << removed.name << ". (Moved to the recycle bin)\n";
    } else {
        cout << "  [!] No student with ID " << id << ".\n";
    }
}

static void updateStudentAction(StudentList& list) {
    int id = readInt("  ID to update: ", 1, 999999999);
    const Node* n = list.findById(id);
    if (n == nullptr) {
        cout << "  [!] No student with ID " << id << ".\n";
        return;
    }
    cout << "  Current record:\n";
    printStudentHeader();
    printStudentRow(n->data);
    cout << "  (press Enter to keep the current value)\n";

    string name = readOptionalText("  New name: ", "Name", n->data.name);
    string dept = readOptionalText("  New department: ", "Department", n->data.department);
    double gpa  = readOptionalGpa("  New GPA: ", n->data.gpa);

    list.updateById(id, name, dept, gpa);
    cout << "  [OK] Student updated.\n";
}

static void searchByIdAction(const StudentList& list) {
    int id = readInt("  ID to search for: ", 1, 999999999);
    const Node* n = list.findById(id);
    if (n == nullptr) {
        cout << "  [!] No student with ID " << id << ".\n";
        return;
    }
    printStudentHeader();
    printStudentRow(n->data);
}

static void searchByNameAction(const StudentList& list) {
    string key = readLine("  Name (or part of it): ");
    if (key.empty()) {
        cout << "  [!] Search text cannot be empty.\n";
        return;
    }
    if (list.searchByName(key) == 0)
        cout << "  [!] No student name contains \"" << key << "\".\n";
}

static void sortAction(StudentList& list) {
    if (list.isEmpty()) {
        cout << "  [!] The list is empty. Nothing to sort.\n";
        return;
    }
    cout << "  Sort by:  1) ID (ascending)   2) GPA (highest first)   3) Name (A-Z)\n";
    int c = readInt("  Choice: ", 1, 3);
    if      (c == 1) list.sortBy(byIdAsc);
    else if (c == 2) list.sortBy(byGpaDesc);
    else             list.sortBy(byNameAsc);
    cout << "  [OK] Sorted.\n";
    list.display();
}

static void topNAction(const StudentList& list) {
    if (list.isEmpty()) {
        cout << "  [!] The list is empty.\n";
        return;
    }
    int n = readInt("  How many top students? ", 1, 100000);

    // Work on a temporary copy so the main list keeps its current order.
    StudentList temp;
    for (const Node* cur = list.getHead(); cur != nullptr; cur = cur->next)
        temp.addStudent(cur->data);
    temp.sortBy(byGpaDesc);

    cout << "  Top " << (n < temp.size() ? n : temp.size()) << " by GPA:\n";
    temp.display(n);
}

static void undoDeleteAction(StudentList& list, StudentStack& bin) {
    Student s;
    if (!bin.peek(s)) {
        cout << "  [!] The recycle bin is empty. Nothing to restore.\n";
        return;
    }
    if (list.findById(s.id) != nullptr) {
        cout << "  [!] Cannot restore " << s.name << ": ID " << s.id
             << " is now used by another student.\n";
        return;
    }
    bin.pop(s);
    list.addStudent(s);
    cout << "  [OK] Restored " << s.name << " (ID " << s.id << ").\n";
}

// ===============================================================
//  main
// ===============================================================
int main() {
    StudentList list;        // data structure #1
    StudentStack bin;        // data structure #2

    int skipped = 0;
    int loaded  = loadFromFile(list, DATA_FILE, skipped);
    cout << "Loaded " << loaded << " student(s) from " << DATA_FILE;
    if (skipped > 0) cout << " (" << skipped << " invalid line(s) skipped)";
    cout << ".\n";

    try {
        bool running = true;
        while (running) {
            printMenu(list.size(), bin.size());
            int choice = readInt("Choose an option: ", 0, 9);
            switch (choice) {
                case 1: addStudentAction(list);          break;
                case 2: deleteStudentAction(list, bin);  break;
                case 3: updateStudentAction(list);       break;
                case 4: searchByIdAction(list);          break;
                case 5: searchByNameAction(list);        break;
                case 6: list.display();                  break;
                case 7: sortAction(list);                break;
                case 8: topNAction(list);                break;
                case 9: undoDeleteAction(list, bin);     break;
                case 0: running = false;                 break;
            }
        }
    } catch (const InputEnded&) {
        cout << "\n[Input ended - saving and exiting]\n";
    }

    if (saveToFile(list, DATA_FILE))
        cout << "Saved " << list.size() << " student(s) to " << DATA_FILE << ". Goodbye!\n";
    else
        cout << "[!] Could not write " << DATA_FILE << ".\n";
    return 0;
}
