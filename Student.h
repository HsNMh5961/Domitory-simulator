#pragma once
#include <ostream>
#include <string>
#include "Enums.h"
#include "Person.h"
#include "Document.h"

class Student : public Person {
private:
    Gender gender_;
    int rank_;
    int majorCode_;
    Status status_;
    std::string studentId_;
    bool wantsDorm_;
    Document* docs_[2]; // 0: national card, 1: diploma

    void clearDocuments();
    void copyDocuments(const Student& other);
public:
    Student();
    Student(const std::string& nationalId, const std::string& fullName, Gender gender,
            const std::string& phone, int rank, int majorCode, bool wantsDorm = false);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();

    Gender getGender() const;
    char getGenderChar() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    std::string getStatusText() const;
    const std::string& getStudentId() const;
    bool wantsDormitory() const;
    void setWantsDormitory(bool value);
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setRank(int rank);
    void setStatus(Status status);
    void setStudentId(const std::string& studentId);

    void setNationalCard(const std::string& cardNumber);
    void setDiploma(double average, int graduationYear);
    bool hasAllDocuments() const;
    bool documentsAreValid() const;
    std::string getDocumentsSummary() const;

    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Student& s);
    std::string getRole() const override;
};
