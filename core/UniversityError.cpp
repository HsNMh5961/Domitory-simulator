#include "UniversityError.h"
UniversityError::UniversityError(const std::string& m) : message_(m) {}
UniversityError::~UniversityError() {}
const std::string& UniversityError::getMessage() const { return message_; }
InvalidInputError::InvalidInputError(const std::string& m) : UniversityError(m) {}
NotFoundError::NotFoundError(const std::string& m) : UniversityError(m) {}
OperationError::OperationError(const std::string& m) : UniversityError(m) {}
