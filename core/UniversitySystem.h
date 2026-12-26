#pragma once
#include <string>
#include "Major.h"
#include "Section.h"
#include "Student.h"

struct MajorReport {
    int code;
    std::string name;
    int capacity;
    int confirmedCount;
    double averageRank;  // 0 if no confirmed students
    int bestRank;        // 0 if no confirmed students
};

class UniversitySystem {
public:
    static constexpr int MAX_STUDENTS = 100;
    static constexpr int MAX_SECTIONS = 10;

private:
    Major majors_[Major::MAJOR_COUNT];
    Student students_[MAX_STUDENTS];
    int studentCount_;
    Section sections_[MAX_SECTIONS];
    int sectionCount_;

    int findIndexByNationalId(const std::string& nationalId) const;  // -1 if not found
    int countActiveInMajor(int majorCode) const;  // Registered + Confirmed

    static std::string trim(const std::string& text);
    static bool allDigits(const std::string& text);
    static int parsePositiveInt(const std::string& text, const std::string& fieldName);

public:
    UniversitySystem();

    // All validation happens here; errors are thrown as UniversityError
    void registerStudent(const std::string& nationalId, const std::string& fullName,
                         const std::string& gender, const std::string& phone,
                         const std::string& rankText, const std::string& majorCodeText);

    std::string confirmStudent(const std::string& nationalId);  // returns new student id
    void rejectStudent(const std::string& nationalId);

    const Student& searchByNationalId(const std::string& nationalId) const;
    int getStudentCount() const;
    const Student& getStudent(int index) const;

    void buildSections();
    int getSectionCount() const;
    const Section& getSection(int index) const;

    const Major& getMajor(int index) const;
    MajorReport getMajorReport(int majorIndex) const;
};
