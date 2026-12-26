#include "Employee.h"
Employee::Employee() : Person(), employeeId_(), password_() {}
Employee::Employee(const std::string& id, const std::string& name, const std::string& phone,
                   const std::string& employeeId, const std::string& password)
    : Person(id, name, phone), employeeId_(employeeId), password_(password) {}
const std::string& Employee::getEmployeeId() const { return employeeId_; }
bool Employee::authenticate(const std::string& pass) const { return pass == password_; }
std::string Employee::getRole() const { return "Employee"; }
