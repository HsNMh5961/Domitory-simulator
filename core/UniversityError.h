#pragma once
#include <string>

class UniversityError {
private:
    std::string message_;
public:
    explicit UniversityError(const std::string& message);
    virtual ~UniversityError();
    const std::string& getMessage() const;
};
class InvalidInputError : public UniversityError {
public: explicit InvalidInputError(const std::string& message);
};
class NotFoundError : public UniversityError {
public: explicit NotFoundError(const std::string& message);
};
class OperationError : public UniversityError {
public: explicit OperationError(const std::string& message);
};
