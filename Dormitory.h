#pragma once
#include "Student.h"

class Dormitory {
public:
    static constexpr int CAPACITY = 20;
    static constexpr int MAX_WAITLIST = 200;
private:
    std::string name_;
    Student* residents_[CAPACITY];
    Student* waitlist_[MAX_WAITLIST];
    int residentCount_;
    int waitlistCount_;
public:
    explicit Dormitory(const std::string& name = "");
    void clear();
    void assign(Student** students, int count, Gender gender);
    const std::string& getName() const;
    int getResidentCount() const;
    int getWaitlistCount() const;
    const Student& getResident(int index) const;
    const Student& getWaitlisted(int index) const;
};
