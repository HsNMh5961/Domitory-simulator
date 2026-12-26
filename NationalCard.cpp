#include "NationalCard.h"
#include "Student.h"
NationalCard::NationalCard(const std::string& n) : cardNumber_(n) {}
const std::string& NationalCard::getCardNumber() const { return cardNumber_; }
std::string NationalCard::getType() const { return "NationalCard"; }
std::string NationalCard::describe() const { return "National card number: " + cardNumber_; }
bool NationalCard::isValid(const Student& s) const { return cardNumber_ == s.getNationalId(); }
Document* NationalCard::clone() const { return new NationalCard(*this); }
