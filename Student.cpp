#include "Student.h"

Student::Student()
    : nationalId_(""), fullName_(""), gender_(Gender::Male), phone_(""),
      rank_(0), majorCode_(0), status_(Status::Registered), studentId_("") {}

Student::Student(const std::string& nationalId, const std::string& fullName, Gender gender,
                 const std::string& phone, int rank, int majorCode)
    : nationalId_(nationalId), fullName_(fullName), gender_(gender), phone_(phone),
      rank_(rank), majorCode_(majorCode), status_(Status::Registered), studentId_("") {}

const std::string& Student::getNationalId() const { return nationalId_; }
const std::string& Student::getFullName() const { return fullName_; }
Gender Student::getGender() const { return gender_; }
char Student::getGenderChar() const { return gender_ == Gender::Male ? 'M' : 'F'; }
const std::string& Student::getPhone() const { return phone_; }
int Student::getRank() const { return rank_; }
int Student::getMajorCode() const { return majorCode_; }
Status Student::getStatus() const { return status_; }
const std::string& Student::getStudentId() const { return studentId_; }

std::string Student::getStatusText() const {
    switch (status_) {
        case Status::Registered: return "Registered";
        case Status::Confirmed:  return "Confirmed";
        case Status::Rejected:   return "Rejected";
    }
    return "Unknown";
}

void Student::setFullName(const std::string& fullName) { fullName_ = fullName; }
void Student::setPhone(const std::string& phone) { phone_ = phone; }
void Student::setRank(int rank) { rank_ = rank; }
void Student::setStatus(Status status) { status_ = status; }
void Student::setStudentId(const std::string& studentId) { studentId_ = studentId; }

bool Student::operator==(const Student& other) const {
    return nationalId_ == other.nationalId_;
}

bool Student::operator<(const Student& other) const {
    return rank_ < other.rank_;
}

std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << '[' << (s.studentId_.empty() ? "--------" : s.studentId_) << "] "
       << s.fullName_ << " (" << s.getGenderChar() << ") | Major: " << s.majorCode_
       << " | Rank: " << s.rank_ << " | " << s.getStatusText();
    return os;
}
