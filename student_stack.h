// student_stack.h
// Data structure #2: a hand-written Stack (LIFO) built from linked nodes.
// Used as a "Recycle Bin": every deleted student is pushed here,
// so the LAST deleted student is the FIRST one that can be restored (Undo).

#ifndef STUDENT_STACK_H
#define STUDENT_STACK_H

#include "student.h"

class StudentStack {
private:
    struct StackNode {
        Student    data;
        StackNode* next;
        StackNode(const Student& s, StackNode* n) : data(s), next(n) {}
    };

    StackNode* topNode;
    int        count;

public:
    StudentStack() : topNode(nullptr), count(0) {}
    ~StudentStack() { clear(); }

    StudentStack(const StudentStack&)            = delete;
    StudentStack& operator=(const StudentStack&) = delete;

    bool isEmpty() const { return topNode == nullptr; }
    int  size()    const { return count; }

    // O(1)
    void push(const Student& s) {
        topNode = new StackNode(s, topNode);
        ++count;
    }

    // O(1) - returns false if the stack is empty
    bool pop(Student& out) {
        if (topNode == nullptr) return false;
        StackNode* old = topNode;
        out     = old->data;
        topNode = old->next;
        delete old;
        --count;
        return true;
    }

    // O(1) - look at the top without removing it
    bool peek(Student& out) const {
        if (topNode == nullptr) return false;
        out = topNode->data;
        return true;
    }

    // O(n)
    void clear() {
        Student tmp;
        while (pop(tmp)) {}
    }
};

#endif
