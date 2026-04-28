#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

struct Student {
    std::string name;
    int grade;

    Student() : name(""), grade(0) {}
    Student(std::string n, int g) : name(n), grade(g) {}

    bool operator<(const Student& o) const {
        return grade < o.grade;
    }

    bool operator==(const Student& o) const {
        return grade == o.grade && name == o.name;
    }
};

inline std::ostream& operator<<(std::ostream& os, const Student& s) {
    return os << s.name << "(" << s.grade << ")";
}

#endif