#include "Section.h"
#include "UniversityError.h"

Section::Section() : id_(""), count_(0) {}

Section::Section(const std::string& id) : id_(id), count_(0) {}

const std::string& Section::getId() const { return id_; }
int Section::getCount() const { return count_; }
bool Section::isFull() const { return count_ >= CAPACITY; }

const Student& Section::getStudent(int index) const {
    if (index < 0 || index >= count_) {
        throw UniversityError("Section student index out of range.");
    }
    return students_[index];
}

Section& Section::operator+=(const Student& student) {
    if (isFull()) {
        throw UniversityError("Section " + id_ + " is full.");
    }
    students_[count_] = student;
    ++count_;
    return *this;
}
