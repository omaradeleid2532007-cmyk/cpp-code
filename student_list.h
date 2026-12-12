// student_list.h
// Data structure #1: a hand-written singly Linked List of students.
// Also contains the searching and sorting algorithms (Merge Sort on a list).
// No STL containers are used for storage.

#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>
#include "student.h"

// ---------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------
inline std::string toLowerStr(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

inline void printStudentHeader() {
    std::cout << "  " << std::left
              << std::setw(11) << "ID"
              << std::setw(24) << "Name"
              << std::setw(16) << "Department"
              << std::setw(5)  << "GPA" << "\n";
    std::cout << "  " << std::string(56, '-') << "\n";
}

inline void printStudentRow(const Student& s) {
    std::cout << "  " << std::left
              << std::setw(11) << s.id
              << std::setw(24) << s.name
              << std::setw(16) << s.department
              << std::fixed << std::setprecision(2) << s.gpa << "\n";
}

// ---------------------------------------------------------------
// Comparators: return true if 'a' must come strictly BEFORE 'b'.
// ---------------------------------------------------------------
typedef bool (*Comparator)(const Student& a, const Student& b);

inline bool byIdAsc(const Student& a, const Student& b)   { return a.id < b.id; }
inline bool byGpaDesc(const Student& a, const Student& b) { return a.gpa > b.gpa; }
inline bool byNameAsc(const Student& a, const Student& b) {
    return toLowerStr(a.name) < toLowerStr(b.name);
}

// ---------------------------------------------------------------
// Node + List
// ---------------------------------------------------------------
struct Node {
    Student data;
    Node*   next;
    explicit Node(const Student& s) : data(s), next(nullptr) {}
};

class StudentList {
private:
    Node* head;
    Node* tail;   // keeps append at O(1)
    int   count;

    // ---- Merge sort helpers (work directly on the nodes, no copying) ----
    static Node* merge(Node* a, Node* b, Comparator before) {
        Node dummy{Student()};
        Node* cur = &dummy;
        while (a != nullptr && b != nullptr) {
            // take from 'b' only if it must come strictly before 'a'
            // (this keeps the sort STABLE)
            if (before(b->data, a->data)) { cur->next = b; b = b->next; }
            else                          { cur->next = a; a = a->next; }
            cur = cur->next;
        }
        cur->next = (a != nullptr) ? a : b;
        return dummy.next;
    }

    static Node* mergeSort(Node* h, Comparator before) {
        if (h == nullptr || h->next == nullptr) return h;   // 0 or 1 node

        // find the middle using slow/fast pointers
        Node* slow = h;
        Node* fast = h->next;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }
        Node* second = slow->next;
        slow->next = nullptr;                               // cut the list in two

        Node* left  = mergeSort(h, before);
        Node* right = mergeSort(second, before);
        return merge(left, right, before);
    }

public:
    StudentList() : head(nullptr), tail(nullptr), count(0) {}
    ~StudentList() { clear(); }

    // The list owns raw memory, so copying is disabled on purpose.
    StudentList(const StudentList&)            = delete;
    StudentList& operator=(const StudentList&) = delete;

    int  size()    const { return count; }
    bool isEmpty() const { return count == 0; }
    const Node* getHead() const { return head; }

    // ---- Add: duplicate check O(n) + append O(1) ----
    bool addStudent(const Student& s) {
        if (findById(s.id) != nullptr) return false;        // IDs must be unique
        Node* n = new Node(s);
        if (head == nullptr) { head = tail = n; }
        else                 { tail->next = n; tail = n; }
        ++count;
        return true;
    }

    // ---- Search by ID: linear search O(n) ----
    const Node* findById(int id) const {
        for (const Node* cur = head; cur != nullptr; cur = cur->next)
            if (cur->data.id == id) return cur;
        return nullptr;
    }

    // ---- Search by name (case-insensitive, partial match): O(n * m) ----
    int searchByName(const std::string& keyword) const {
        const std::string key = toLowerStr(keyword);
        int found = 0;
        for (const Node* cur = head; cur != nullptr; cur = cur->next) {
            if (toLowerStr(cur->data.name).find(key) != std::string::npos) {
                if (found == 0) printStudentHeader();
                printStudentRow(cur->data);
                ++found;
            }
        }
        return found;
    }

    // ---- Update: O(n) to find the node, O(1) to change it ----
    bool updateById(int id, const std::string& name,
                    const std::string& department, double gpa) {
        for (Node* cur = head; cur != nullptr; cur = cur->next) {
            if (cur->data.id == id) {
                cur->data.name       = name;
                cur->data.department = department;
                cur->data.gpa        = gpa;
                return true;
            }
        }
        return false;
    }

    // ---- Delete: O(n) to find, O(1) to unlink ----
    bool removeById(int id, Student& removed) {
        Node* prev = nullptr;
        Node* cur  = head;
        while (cur != nullptr && cur->data.id != id) {
            prev = cur;
            cur  = cur->next;
        }
        if (cur == nullptr) return false;                   // not found / empty list

        if (prev == nullptr) head = cur->next;              // deleting the head
        else                 prev->next = cur->next;        // middle or tail
        if (cur == tail)     tail = prev;                   // deleting the tail

        removed = cur->data;
        delete cur;
        --count;
        return true;
    }

    // ---- Sort: Merge Sort on a linked list, O(n log n) time ----
    void sortBy(Comparator before) {
        head = mergeSort(head, before);
        // re-find the tail after sorting: O(n)
        tail = head;
        while (tail != nullptr && tail->next != nullptr) tail = tail->next;
    }

    // ---- Display: O(n) ----
    // limit < 0 means "show everything"
    void display(int limit = -1) const {
        if (head == nullptr) { std::cout << "  (the list is empty)\n"; return; }
        printStudentHeader();
        int shown = 0;
        for (const Node* cur = head; cur != nullptr; cur = cur->next) {
            if (limit >= 0 && shown >= limit) break;
            printStudentRow(cur->data);
            ++shown;
        }
    }

    void clear() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail  = nullptr;
        count = 0;
    }
};

#endif
