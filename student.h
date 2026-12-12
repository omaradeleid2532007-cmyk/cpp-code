// student.h
// Basic entity used by the whole project.

#ifndef STUDENT_H
#define STUDENT_H

#include <string>

struct Student {
    int         id;          // unique university ID
    std::string name;
    std::string department;
    double      gpa;         // 0.0 - 4.0

    Student() : id(0), name(""), department(""), gpa(0.0) {}

    Student(int id, const std::string& name,
            const std::string& department, double gpa)
        : id(id), name(name), department(department), gpa(gpa) {}
};

#endif
