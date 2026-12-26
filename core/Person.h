#pragma once
#include <string>

class Person {
private:
    std::string nationalId_;
    std::string fullName_;
    std::string phone_;
protected:
    void setPersonName(const std::string& value);
    void setPersonPhone(const std::string& value);
public:
    Person();
    Person(const std::string& nationalId, const std::string& fullName, const std::string& phone);
    virtual ~Person();
    const std::string& getNationalId() const;
    const std::string& getFullName() const;
    const std::string& getPhone() const;
    virtual std::string getRole() const = 0;
};
