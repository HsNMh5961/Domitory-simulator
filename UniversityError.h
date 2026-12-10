#pragma once
#include <string>

// Simple standalone error class (no inheritance in phase 1)
class UniversityError {
private:
    std::string message_;

public:
    explicit UniversityError(const std::string& message);
    const std::string& getMessage() const;
};
