#pragma once
#include <ostream>
#include <string>
#include "Enums.h"

class Student {
private:
    std::string nationalId_;
    std::string fullName_;
    Gender gender_;
    std::string phone_;
    int rank_;
    int majorCode_;
    Status status_;
    std::string studentId_;

public:
    Student();
    Student(const std::string& nationalId, const std::string& fullName, Gender gender,
            const std::string& phone, int rank, int majorCode);

    // Getters (const)
    const std::string& getNationalId() const;
    const std::string& getFullName() const;
    Gender getGender() const;
    char getGenderChar() const;
    const std::string& getPhone() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStatusText() const;
    const std::string& getStudentId() const;

    // Setters
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setRank(int rank);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);

    // Operators
    bool operator==(const Student& other) const;  // same national id
    bool operator<(const Student& other) const;   // better (smaller) rank
    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};
