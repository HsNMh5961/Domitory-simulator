#pragma once
#include <string>

class Major {
public:
    static constexpr int MAJOR_COUNT = 3;
    static constexpr int FIRST_CODE = 11;

private:
    int code_;
    std::string name_;
    int capacity_;

    // static member: per-major sequence counter used for student ids
    static int sequence_[MAJOR_COUNT];

public:
    Major();
    Major(int code, const std::string& name, int capacity);

    int getCode() const;
    const std::string& getName() const;
    int getCapacity() const;

    static bool isValidCode(int code);
    // Builds ids like 40511001 = 405 + majorCode + 3-digit sequence
    static std::string generateStudentId(int majorCode);
};
