#pragma once
#include "Person.h"
#include <string>

class Employee : public Person {
private:
    std::string employeeId_;
    std::string password_;
public:
    Employee();
    Employee(const std::string& nationalId, const std::string& fullName,
             const std::string& phone, const std::string& employeeId,
             const std::string& password);
    const std::string& getEmployeeId() const;
    bool authenticate(const std::string& pass) const;
    std::string getRole() const override;
};
