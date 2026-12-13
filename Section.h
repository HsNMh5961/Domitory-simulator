#pragma once
#include <string>
#include "Student.h"

class Section {
public:
    static constexpr int CAPACITY = 20;

private:
    std::string id_;
    Student students_[CAPACITY];
    int count_;

public:
    Section();
    explicit Section(const std::string& id);

    const std::string& getId() const;
    int getCount() const;
    bool isFull() const;
    const Student& getStudent(int index) const;

    // Adds a student to the section (throws UniversityError if full)
    Section& operator+=(const Student& student);
};
