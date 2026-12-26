#pragma once
#include "Document.h"
#include <string>

class NationalCard : public Document {
private:
    std::string cardNumber_;
public:
    explicit NationalCard(const std::string& cardNumber);
    const std::string& getCardNumber() const;
    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
    Document* clone() const override;
};
