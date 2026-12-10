#include "UniversityError.h"

UniversityError::UniversityError(const std::string& message) : message_(message) {}

const std::string& UniversityError::getMessage() const {
    return message_;
}
