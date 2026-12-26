#include "Person.h"
Person::Person() : nationalId_(), fullName_(), phone_() {}
Person::Person(const std::string& id, const std::string& name, const std::string& phone)
    : nationalId_(id), fullName_(name), phone_(phone) {}
Person::~Person() {}
const std::string& Person::getNationalId() const { return nationalId_; }
const std::string& Person::getFullName() const { return fullName_; }
const std::string& Person::getPhone() const { return phone_; }

void Person::setPersonName(const std::string& v) { fullName_ = v; }
void Person::setPersonPhone(const std::string& v) { phone_ = v; }
