#include "UniversitySystem.h"
#include "UniversityError.h"
#include <cmath>
#include <utility>
#include <sstream>

UniversitySystem::UniversitySystem()
    : students_(new Student*[INITIAL_CAPACITY]), studentCount_(0),
      studentCapacity_(INITIAL_CAPACITY), sectionCount_(0),
      boysDorm_("Lavizan-Boys"), girlsDorm_("Lavizan-Girls") {
    for (int i = 0; i < studentCapacity_; ++i) students_[i] = nullptr;
    majors_[0] = Major(11, "Computer Engineering", 40);
    majors_[1] = Major(12, "Electrical Engineering", 40);
    majors_[2] = Major(13, "Mechanical Engineering", 30);
}
UniversitySystem::UniversitySystem(const UniversitySystem& o)
    : students_(nullptr), studentCount_(0), studentCapacity_(0), sectionCount_(o.sectionCount_),
      boysDorm_("Lavizan-Boys"), girlsDorm_("Lavizan-Girls") { copyFrom(o); }
UniversitySystem& UniversitySystem::operator=(const UniversitySystem& o) {
    if (this != &o) { release(); copyFrom(o); }
    return *this;
}
UniversitySystem::~UniversitySystem() { release(); }
void UniversitySystem::release() {
    if (students_) {
        for (int i = 0; i < studentCount_; ++i) delete students_[i];
        delete[] students_;
    }
    students_ = nullptr; studentCount_ = 0; studentCapacity_ = 0;
}
void UniversitySystem::copyFrom(const UniversitySystem& o) {
    for (int i = 0; i < Major::MAJOR_COUNT; ++i) majors_[i] = o.majors_[i];
    studentCapacity_ = o.studentCapacity_ > 0 ? o.studentCapacity_ : INITIAL_CAPACITY;
    students_ = new Student*[studentCapacity_];
    for (int i = 0; i < studentCapacity_; ++i) students_[i] = nullptr;
    try {
        for (int i = 0; i < o.studentCount_; ++i) {
            students_[i] = new Student(*o.students_[i]);
            ++studentCount_;
        }
    } catch (...) { release(); throw; }
    sectionCount_ = o.sectionCount_;
    for (int i = 0; i < sectionCount_; ++i) sections_[i] = o.sections_[i];
    rebuildDormitories();
}
void UniversitySystem::resizeIfNeeded() {
    if (studentCount_ < studentCapacity_) return;
    int newCapacity = studentCapacity_ * 2;
    Student** next = new Student*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) next[i] = nullptr;
    for (int i = 0; i < studentCount_; ++i) next[i] = students_[i];
    delete[] students_; students_ = next; studentCapacity_ = newCapacity;
}
std::string UniversitySystem::trim(const std::string& s) {
    const std::string ws = " \t\r\n";
    std::string::size_type a = s.find_first_not_of(ws);
    if (a == std::string::npos) return "";
    return s.substr(a, s.find_last_not_of(ws) - a + 1);
}
bool UniversitySystem::allDigits(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) if (c < '0' || c > '9') return false;
    return true;
}
int UniversitySystem::parsePositiveInt(const std::string& s, const std::string& field) {
    std::string t = trim(s);
    if (!allDigits(t) || t.size() > 9) throw InvalidInputError(field + " must be a positive integer.");
    int v = 0; for (char c : t) v = v * 10 + c - '0';
    if (v <= 0) throw InvalidInputError(field + " must be a positive integer.");
    return v;
}
int UniversitySystem::findIndexByNationalId(const std::string& id) const {
    for (int i = 0; i < studentCount_; ++i) if (students_[i]->getNationalId() == id) return i;
    return -1;
}
int UniversitySystem::countActiveInMajor(int code) const {
    int n = 0; for (int i = 0; i < studentCount_; ++i)
        if (students_[i]->getMajorCode() == code && students_[i]->getStatus() != Status::Rejected) ++n;
    return n;
}
void UniversitySystem::registerStudent(const std::string& nationalId, const std::string& fullName,
        const std::string& gender, const std::string& phone, const std::string& rankText,
        const std::string& majorText, bool wantsDorm) {
    std::string id = trim(nationalId), name = trim(fullName), g = trim(gender), ph = trim(phone);
    if (id.size() != 10 || !allDigits(id)) throw InvalidInputError("National id must be exactly 10 digits.");
    if (name.empty() || name.find(',') != std::string::npos) throw InvalidInputError("Name must not be empty or contain a comma.");
    Gender gv;
    if (g == "M" || g == "m") gv = Gender::Male;
    else if (g == "F" || g == "f") gv = Gender::Female;
    else throw InvalidInputError("Gender must be M or F.");
    if (ph.size() != 11 || !allDigits(ph) || ph.substr(0, 2) != "09") throw InvalidInputError("Phone must be 11 digits and start with 09.");
    int rank = parsePositiveInt(rankText, "Rank"), code = parsePositiveInt(majorText, "Major code");
    if (!Major::isValidCode(code)) throw InvalidInputError("Major code must be 11, 12 or 13.");
    if (findIndexByNationalId(id) != -1) throw OperationError("A student with this national id already exists.");
    if (countActiveInMajor(code) >= majors_[code - Major::FIRST_CODE].getCapacity())
        throw OperationError("Capacity of this major is full.");
    resizeIfNeeded();
    students_[studentCount_++] = new Student(id, name, gv, ph, rank, code, wantsDorm);
}
void UniversitySystem::addNationalCard(const std::string& id, const std::string& card) {
    int i = findIndexByNationalId(trim(id)); if (i < 0) throw NotFoundError("Student not found.");
    students_[i]->setNationalCard(card); // document validity is checked only at confirmation
}
void UniversitySystem::addDiploma(const std::string& id, double average, int year) {
    int i = findIndexByNationalId(trim(id)); if (i < 0) throw NotFoundError("Student not found.");
    students_[i]->setDiploma(average, year); // even invalid documents are stored; confirmation validates them
}
std::string UniversitySystem::confirmStudent(const std::string& id) {
    int i = findIndexByNationalId(trim(id)); if (i < 0) throw NotFoundError("Student not found.");
    Student& s = *students_[i];
    if (s.getStatus() != Status::Registered) throw OperationError("Only a Registered student can be confirmed.");
    if (!s.hasAllDocuments()) throw OperationError("Both national card and diploma must be submitted before confirmation.");
    if (!s.documentsAreValid()) throw OperationError("One or more submitted documents are invalid.");
    std::string newId = Major::generateStudentId(s.getMajorCode());
    s.setStudentId(newId); s.setStatus(Status::Confirmed); return newId;
}
void UniversitySystem::rejectStudent(const std::string& id) {
    int i = findIndexByNationalId(trim(id)); if (i < 0) throw NotFoundError("Student not found.");
    if (students_[i]->getStatus() == Status::Rejected) throw OperationError("Student is already rejected.");
    students_[i]->setStatus(Status::Rejected);
}
const Student& UniversitySystem::searchByNationalId(const std::string& id) const {
    int i = findIndexByNationalId(trim(id)); if (i < 0) throw NotFoundError("Student not found."); return *students_[i];
}
int UniversitySystem::getStudentCount() const { return studentCount_; }
const Student& UniversitySystem::getStudent(int i) const {
    if (i < 0 || i >= studentCount_) throw OperationError("Student index out of range.");
    return *students_[i];
}
void UniversitySystem::buildSections() {
    sectionCount_ = 0;
    for (int m = 0; m < Major::MAJOR_COUNT; ++m) {
        int code = majors_[m].getCode(); Student* temp[100]; int n = 0;
        for (int i = 0; i < studentCount_; ++i)
            if (students_[i]->getMajorCode() == code && students_[i]->getStatus() == Status::Confirmed) temp[n++] = students_[i];
        for (int i = 0; i < n - 1; ++i) for (int j = 0; j < n - i - 1; ++j)
            if (*temp[j + 1] < *temp[j]) { Student* t = temp[j]; temp[j] = temp[j + 1]; temp[j + 1] = t; }
        if (!n) continue;
        int groups = static_cast<int>(std::ceil(n / static_cast<double>(Section::CAPACITY)));
        if (sectionCount_ + groups > MAX_SECTIONS) throw OperationError("Too many sections.");
        int base = sectionCount_;
        for (int g = 0; g < groups; ++g)
            sections_[base + g] = Section(std::to_string(code) + "-" + static_cast<char>('A' + g));
        sectionCount_ += groups;
        for (int i = 0; i < n; ++i) sections_[base + i % groups] += *temp[i];
    }
}
int UniversitySystem::getSectionCount() const { return sectionCount_; }
const Section& UniversitySystem::getSection(int i) const {
    if (i < 0 || i >= sectionCount_) throw OperationError("Section index out of range.");
    return sections_[i];
}
const Major& UniversitySystem::getMajor(int i) const {
    if (i < 0 || i >= Major::MAJOR_COUNT) throw OperationError("Major index out of range.");
    return majors_[i];
}
MajorReport UniversitySystem::getMajorReport(int index) const {
    const Major& m = getMajor(index); MajorReport r{m.getCode(), m.getName(), m.getCapacity(), 0, 0.0, 0};
    long long sum = 0;
    for (int i = 0; i < studentCount_; ++i) if (students_[i]->getMajorCode() == r.code && students_[i]->getStatus() == Status::Confirmed) {
        int rank = students_[i]->getRank(); sum += rank;
        if (r.confirmedCount == 0 || rank < r.bestRank) r.bestRank = rank;
        ++r.confirmedCount;
    }
    if (r.confirmedCount) r.averageRank = static_cast<double>(sum) / r.confirmedCount;
    return r;
}
void UniversitySystem::assignDormitories() {
    boysDorm_.assign(students_, studentCount_, Gender::Male);
    girlsDorm_.assign(students_, studentCount_, Gender::Female);
}
void UniversitySystem::rebuildDormitories() { assignDormitories(); }
const Dormitory& UniversitySystem::getBoysDormitory() const { return boysDorm_; }
const Dormitory& UniversitySystem::getGirlsDormitory() const { return girlsDorm_; }
