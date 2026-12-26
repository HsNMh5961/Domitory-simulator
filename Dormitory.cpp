#include "Dormitory.h"
#include "UniversityError.h"
#include <algorithm>

Dormitory::Dormitory(const std::string& name)
    : name_(name), residentCount_(0), waitlistCount_(0) {
    for (int i = 0; i < CAPACITY; ++i) residents_[i] = nullptr;
    for (int i = 0; i < MAX_WAITLIST; ++i) waitlist_[i] = nullptr;
}
void Dormitory::clear() {
    residentCount_ = waitlistCount_ = 0;
    for (int i = 0; i < CAPACITY; ++i) residents_[i] = nullptr;
    for (int i = 0; i < MAX_WAITLIST; ++i) waitlist_[i] = nullptr;
}
void Dormitory::assign(Student** students, int count, Gender gender) {
    clear();
    Student* eligible[MAX_WAITLIST];
    int n = 0;
    for (int i = 0; i < count && n < MAX_WAITLIST; ++i) {
        if (students[i]->getStatus() == Status::Confirmed &&
            students[i]->wantsDormitory() && students[i]->getGender() == gender)
            eligible[n++] = students[i];
    }
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (*eligible[j + 1] < *eligible[j]) {
                Student* t = eligible[j]; eligible[j] = eligible[j + 1]; eligible[j + 1] = t;
            }
    for (int i = 0; i < n; ++i) {
        if (i < CAPACITY) residents_[residentCount_++] = eligible[i];
        else waitlist_[waitlistCount_++] = eligible[i];
    }
}
const std::string& Dormitory::getName() const { return name_; }
int Dormitory::getResidentCount() const { return residentCount_; }
int Dormitory::getWaitlistCount() const { return waitlistCount_; }
const Student& Dormitory::getResident(int i) const {
    if (i < 0 || i >= residentCount_) throw OperationError("Dormitory resident index out of range.");
    return *residents_[i];
}
const Student& Dormitory::getWaitlisted(int i) const {
    if (i < 0 || i >= waitlistCount_) throw OperationError("Dormitory waitlist index out of range.");
    return *waitlist_[i];
}
