#include "UniversitySystem.h"
#include <cmath>
#include <utility>
#include "UniversityError.h"

UniversitySystem::UniversitySystem() : studentCount_(0), sectionCount_(0) {
    majors_[0] = Major(11, "Computer Engineering", 40);
    majors_[1] = Major(12, "Electrical Engineering", 40);
    majors_[2] = Major(13, "Mechanical Engineering", 30);
}

// ---------- helpers ----------

std::string UniversitySystem::trim(const std::string& text) {
    const std::string spaces = " \t\r\n";
    std::string::size_type first = text.find_first_not_of(spaces);
    if (first == std::string::npos) return "";
    std::string::size_type last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

bool UniversitySystem::allDigits(const std::string& text) {
    if (text.empty()) return false;
    for (std::string::size_type i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
    }
    return true;
}

int UniversitySystem::parsePositiveInt(const std::string& text, const std::string& fieldName) {
    std::string t = trim(text);
    if (!allDigits(t) || t.size() > 9) {
        throw UniversityError(fieldName + " must be a positive integer.");
    }
    int value = 0;
    for (std::string::size_type i = 0; i < t.size(); ++i) {
        value = value * 10 + (t[i] - '0');
    }
    if (value <= 0) {
        throw UniversityError(fieldName + " must be a positive integer.");
    }
    return value;
}

int UniversitySystem::findIndexByNationalId(const std::string& nationalId) const {
    for (int i = 0; i < studentCount_; ++i) {
        if (students_[i].getNationalId() == nationalId) return i;
    }
    return -1;
}

int UniversitySystem::countActiveInMajor(int majorCode) const {
    int count = 0;
    for (int i = 0; i < studentCount_; ++i) {
        if (students_[i].getMajorCode() == majorCode &&
            students_[i].getStatus() != Status::Rejected) {
            ++count;
        }
    }
    return count;
}

// ---------- registration ----------

void UniversitySystem::registerStudent(const std::string& nationalId, const std::string& fullName,
                                       const std::string& gender, const std::string& phone,
                                       const std::string& rankText, const std::string& majorCodeText) {
    std::string id = trim(nationalId);
    if (id.size() != 10 || !allDigits(id)) {
        throw UniversityError("National id must be exactly 10 digits.");
    }

    std::string name = trim(fullName);
    if (name.empty()) {
        throw UniversityError("Name must not be empty.");
    }
    if (name.find(',') != std::string::npos) {
        throw UniversityError("Name must not contain a comma.");
    }

    std::string g = trim(gender);
    Gender genderValue;
    if (g == "M" || g == "m") {
        genderValue = Gender::Male;
    } else if (g == "F" || g == "f") {
        genderValue = Gender::Female;
    } else {
        throw UniversityError("Gender must be M or F.");
    }

    std::string ph = trim(phone);
    if (ph.size() != 11 || !allDigits(ph) || ph.substr(0, 2) != "09") {
        throw UniversityError("Phone must be 11 digits and start with 09.");
    }

    int rank = parsePositiveInt(rankText, "Rank");

    int majorCode = parsePositiveInt(majorCodeText, "Major code");
    if (!Major::isValidCode(majorCode)) {
        throw UniversityError("Major code must be 11, 12 or 13.");
    }

    if (findIndexByNationalId(id) != -1) {
        throw UniversityError("A student with this national id already exists.");
    }
    if (studentCount_ >= MAX_STUDENTS) {
        throw UniversityError("System is full (maximum 100 students).");
    }
    const Major& major = majors_[majorCode - Major::FIRST_CODE];
    if (countActiveInMajor(majorCode) >= major.getCapacity()) {
        throw UniversityError("Capacity of major " + std::to_string(majorCode) + " is full.");
    }

    students_[studentCount_] = Student(id, name, genderValue, ph, rank, majorCode);
    ++studentCount_;
}

// ---------- confirm / reject ----------

std::string UniversitySystem::confirmStudent(const std::string& nationalId) {
    int idx = findIndexByNationalId(trim(nationalId));
    if (idx == -1) {
        throw UniversityError("Student not found.");
    }
    Student& s = students_[idx];
    if (s.getStatus() != Status::Registered) {
        throw UniversityError("Only a Registered student can be confirmed (current: " +
                              s.getStatusText() + ").");
    }
    std::string newId = Major::generateStudentId(s.getMajorCode());
    s.setStudentId(newId);
    s.setStatus(Status::Confirmed);
    return newId;
}

void UniversitySystem::rejectStudent(const std::string& nationalId) {
    int idx = findIndexByNationalId(trim(nationalId));
    if (idx == -1) {
        throw UniversityError("Student not found.");
    }
    if (students_[idx].getStatus() == Status::Rejected) {
        throw UniversityError("Student is already rejected.");
    }
    students_[idx].setStatus(Status::Rejected);  // irreversible; frees major capacity
}

// ---------- search / list ----------

const Student& UniversitySystem::searchByNationalId(const std::string& nationalId) const {
    int idx = findIndexByNationalId(trim(nationalId));
    if (idx == -1) {
        throw UniversityError("Student not found.");
    }
    return students_[idx];
}

int UniversitySystem::getStudentCount() const { return studentCount_; }

const Student& UniversitySystem::getStudent(int index) const {
    if (index < 0 || index >= studentCount_) {
        throw UniversityError("Student index out of range.");
    }
    return students_[index];
}

// ---------- sections ----------

void UniversitySystem::buildSections() {
    sectionCount_ = 0;
    for (int m = 0; m < Major::MAJOR_COUNT; ++m) {
        int code = majors_[m].getCode();

        // collect confirmed students of this major
        Student temp[MAX_STUDENTS];
        int n = 0;
        for (int i = 0; i < studentCount_; ++i) {
            if (students_[i].getMajorCode() == code &&
                students_[i].getStatus() == Status::Confirmed) {
                temp[n] = students_[i];
                ++n;
            }
        }
        if (n == 0) continue;

        // bubble sort by rank using operator<
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - 1 - i; ++j) {
                if (temp[j + 1] < temp[j]) {
                    std::swap(temp[j], temp[j + 1]);
                }
            }
        }

        int groups = static_cast<int>(std::ceil(n / static_cast<double>(Section::CAPACITY)));
        if (sectionCount_ + groups > MAX_SECTIONS) {
            throw UniversityError("Too many sections.");
        }
        int base = sectionCount_;
        for (int g = 0; g < groups; ++g) {
            std::string sectionId = std::string(1, static_cast<char>('A' + g)) + "-" +
                                    std::to_string(code);
            sections_[base + g] = Section(sectionId);
        }
        sectionCount_ += groups;

        // round-robin distribution
        for (int i = 0; i < n; ++i) {
            sections_[base + (i % groups)] += temp[i];
        }
    }
}

int UniversitySystem::getSectionCount() const { return sectionCount_; }

const Section& UniversitySystem::getSection(int index) const {
    if (index < 0 || index >= sectionCount_) {
        throw UniversityError("Section index out of range.");
    }
    return sections_[index];
}

// ---------- majors / report ----------

const Major& UniversitySystem::getMajor(int index) const {
    if (index < 0 || index >= Major::MAJOR_COUNT) {
        throw UniversityError("Major index out of range.");
    }
    return majors_[index];
}

MajorReport UniversitySystem::getMajorReport(int majorIndex) const {
    const Major& major = getMajor(majorIndex);
    MajorReport report;
    report.code = major.getCode();
    report.name = major.getName();
    report.capacity = major.getCapacity();
    report.confirmedCount = 0;
    report.averageRank = 0.0;
    report.bestRank = 0;

    long long sum = 0;
    for (int i = 0; i < studentCount_; ++i) {
        if (students_[i].getMajorCode() == report.code &&
            students_[i].getStatus() == Status::Confirmed) {
            int rank = students_[i].getRank();
            sum += rank;
            if (report.confirmedCount == 0 || rank < report.bestRank) {
                report.bestRank = rank;
            }
            ++report.confirmedCount;
        }
    }
    if (report.confirmedCount > 0) {
        report.averageRank = static_cast<double>(sum) / report.confirmedCount;
    }
    return report;
}
