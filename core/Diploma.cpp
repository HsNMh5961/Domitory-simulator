#include "Diploma.h"
#include <sstream>
Diploma::Diploma(double average, int year) : average_(average), graduationYear_(year) {}
double Diploma::getAverage() const { return average_; }
int Diploma::getGraduationYear() const { return graduationYear_; }
std::string Diploma::getType() const { return "Diploma"; }
std::string Diploma::describe() const {
    std::ostringstream out; out << "Average: " << average_ << ", graduation year: " << graduationYear_;
    return out.str();
}
bool Diploma::isValid(const Student&) const {
    return average_ >= 12.0 && average_ <= 20.0 &&
           (graduationYear_ == 1404 || graduationYear_ == 1405);
}
Document* Diploma::clone() const { return new Diploma(*this); }
