#pragma once
#include <string>
#include "Major.h"
#include "Section.h"
#include "Student.h"
#include "Dormitory.h"

struct MajorReport {
    int code;
    std::string name;
    int capacity;
    int confirmedCount;
    double averageRank;
    int bestRank;
};

class UniversitySystem {
public:
    static constexpr int INITIAL_CAPACITY = 10;
    static constexpr int MAX_STUDENTS = 100; // legacy Phase 1 reference; storage now grows dynamically
    static constexpr int MAX_SECTIONS = 10;
private:
    Major majors_[Major::MAJOR_COUNT];
    Student** students_;
    int studentCount_;
    int studentCapacity_;
    Section sections_[MAX_SECTIONS];
    int sectionCount_;
    Dormitory boysDorm_;
    Dormitory girlsDorm_;

    void resizeIfNeeded();
    void release();
    void copyFrom(const UniversitySystem& other);
    void rebuildDormitories();
    int findIndexByNationalId(const std::string& nationalId) const;
    int countActiveInMajor(int majorCode) const;
    static std::string trim(const std::string& text);
    static bool allDigits(const std::string& text);
    static int parsePositiveInt(const std::string& text, const std::string& fieldName);
public:
    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();

    void registerStudent(const std::string& nationalId, const std::string& fullName,
                         const std::string& gender, const std::string& phone,
                         const std::string& rankText, const std::string& majorCodeText,
                         bool wantsDorm = false);
    void addNationalCard(const std::string& nationalId, const std::string& cardNumber);
    void addDiploma(const std::string& nationalId, double average, int graduationYear);
    std::string confirmStudent(const std::string& nationalId);
    void rejectStudent(const std::string& nationalId);
    const Student& searchByNationalId(const std::string& nationalId) const;
    int getStudentCount() const;
    const Student& getStudent(int index) const;
    void buildSections();
    int getSectionCount() const;
    const Section& getSection(int index) const;
    const Major& getMajor(int index) const;
    MajorReport getMajorReport(int majorIndex) const;
    void assignDormitories();
    const Dormitory& getBoysDormitory() const;
    const Dormitory& getGirlsDormitory() const;
};
