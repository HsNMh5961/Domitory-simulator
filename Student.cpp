#include "Student.h"
#include "NationalCard.h"
#include "Diploma.h"
#include "UniversityError.h"

Student::Student()
    : Person(), gender_(Gender::Male), rank_(0), majorCode_(0),
      status_(Status::Registered), studentId_(), wantsDorm_(false) {
    docs_[0] = nullptr; docs_[1] = nullptr;
}
Student::Student(const std::string& id, const std::string& name, Gender gender,
                 const std::string& phone, int rank, int majorCode, bool wantsDorm)
    : Person(id, name, phone), gender_(gender), rank_(rank), majorCode_(majorCode),
      status_(Status::Registered), studentId_(), wantsDorm_(wantsDorm) {
    docs_[0] = nullptr; docs_[1] = nullptr;
}
Student::Student(const Student& other)
    : Person(other.getNationalId(), other.getFullName(), other.getPhone()),
      gender_(other.gender_), rank_(other.rank_), majorCode_(other.majorCode_),
      status_(other.status_), studentId_(other.studentId_), wantsDorm_(other.wantsDorm_) {
    docs_[0] = nullptr; docs_[1] = nullptr; copyDocuments(other);
}
Student& Student::operator=(const Student& other) {
    if (this != &other) {
        Document* first = other.docs_[0] ? other.docs_[0]->clone() : nullptr;
        Document* second = nullptr;
        try { second = other.docs_[1] ? other.docs_[1]->clone() : nullptr; }
        catch (...) { delete first; throw; }
        clearDocuments();
        Person::operator=(other);
        gender_ = other.gender_; rank_ = other.rank_; majorCode_ = other.majorCode_;
        status_ = other.status_; studentId_ = other.studentId_; wantsDorm_ = other.wantsDorm_;
        docs_[0] = first; docs_[1] = second;
    }
    return *this;
}
Student::~Student() { clearDocuments(); }
void Student::clearDocuments() { delete docs_[0]; delete docs_[1]; docs_[0] = nullptr; docs_[1] = nullptr; }
void Student::copyDocuments(const Student& o) {
    docs_[0] = nullptr;
    docs_[1] = nullptr;
    try {
        docs_[0] = o.docs_[0] ? o.docs_[0]->clone() : nullptr;
        docs_[1] = o.docs_[1] ? o.docs_[1]->clone() : nullptr;
    } catch (...) {
        clearDocuments();
        throw;
    }
}
Gender Student::getGender() const { return gender_; }
char Student::getGenderChar() const { return gender_ == Gender::Male ? 'M' : 'F'; }
int Student::getRank() const { return rank_; }
int Student::getMajorCode() const { return majorCode_; }
Status Student::getStatus() const { return status_; }
std::string Student::getStatusText() const {
    switch (status_) { case Status::Registered: return "Registered"; case Status::Confirmed: return "Confirmed"; case Status::Rejected: return "Rejected"; }
    return "Unknown";
}
const std::string& Student::getStudentId() const { return studentId_; }
bool Student::wantsDormitory() const { return wantsDorm_; }
void Student::setWantsDormitory(bool v) { wantsDorm_ = v; }
void Student::setFullName(const std::string& n) { setPersonName(n); }
void Student::setPhone(const std::string& p) { setPersonPhone(p); }
void Student::setRank(int r) { rank_ = r; }
void Student::setStatus(Status s) { status_ = s; }
void Student::setStudentId(const std::string& id) { studentId_ = id; }
void Student::setNationalCard(const std::string& n) {
    Document* replacement = new NationalCard(n); delete docs_[0]; docs_[0] = replacement;
}
void Student::setDiploma(double a, int y) {
    Document* replacement = new Diploma(a, y); delete docs_[1]; docs_[1] = replacement;
}
bool Student::hasAllDocuments() const { return docs_[0] && docs_[1]; }
bool Student::documentsAreValid() const {
    if (!hasAllDocuments()) return false;
    for (int i = 0; i < 2; ++i) if (!docs_[i]->isValid(*this)) return false;
    return true;
}
std::string Student::getDocumentsSummary() const {
    std::string result;
    for (int i = 0; i < 2; ++i) {
        if (i) result += " | ";
        result += docs_[i] ? docs_[i]->getType() + ": " + docs_[i]->describe() : "Missing document";
    }
    return result;
}
bool Student::operator==(const Student& o) const { return getNationalId() == o.getNationalId(); }
bool Student::operator<(const Student& o) const { return rank_ < o.rank_; }
std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << '[' << (s.studentId_.empty() ? "--------" : s.studentId_) << "] "
       << s.getFullName() << " (" << s.getGenderChar() << ") | Major: " << s.majorCode_
       << " | Rank: " << s.rank_ << " | " << s.getStatusText()
       << " | Dorm: " << (s.wantsDorm_ ? "Yes" : "No");
    return os;
}
std::string Student::getRole() const { return "Student"; }
