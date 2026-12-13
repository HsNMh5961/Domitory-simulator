#include "Major.h"
#include <iomanip>
#include <sstream>
#include "UniversityError.h"

int Major::sequence_[Major::MAJOR_COUNT] = {0, 0, 0};

Major::Major() : code_(0), name_(""), capacity_(0) {}

Major::Major(int code, const std::string& name, int capacity)
    : code_(code), name_(name), capacity_(capacity) {}

int Major::getCode() const { return code_; }
const std::string& Major::getName() const { return name_; }
int Major::getCapacity() const { return capacity_; }

bool Major::isValidCode(int code) {
    return code >= FIRST_CODE && code < FIRST_CODE + MAJOR_COUNT;
}

std::string Major::generateStudentId(int majorCode) {
    if (!isValidCode(majorCode)) {
        throw UniversityError("Invalid major code.");
    }
    int idx = majorCode - FIRST_CODE;
    if (sequence_[idx] >= 999) {
        throw UniversityError("Student id sequence is exhausted for this major.");
    }
    ++sequence_[idx];
    std::ostringstream oss;
    oss << "405" << majorCode << std::setw(3) << std::setfill('0') << sequence_[idx];
    return oss.str();
}
