#pragma once
#include <string>
class Student;

class Document {
public:
    virtual ~Document();
    virtual std::string getType() const = 0;
    virtual std::string describe() const = 0;
    virtual bool isValid(const Student& student) const = 0;
    virtual Document* clone() const = 0;
};
