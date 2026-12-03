#include "Patron.h"
#include <iostream>

Patron::Patron() {
    username = "";
    cardNumber = "";
    owedFees = 0;
}

Patron::Patron(std::string username, std::string cardNumber, int owedFees) {
    this->username = username;
    this->cardNumber = cardNumber;
    this->owedFees = owedFees;
}

// getters, just return
std::string Patron::getUsername() const { return username; }
std::string Patron::getCardNumber() const { return cardNumber; }
int Patron::getOwedFees() const { return owedFees; }

// owe money if fees bigger than 0
bool Patron::owesFees() const {
    return owedFees > 0;
}

// set fee, but no negative
void Patron::setFees(int fees) {
    if (fees >= 0) {
        owedFees = fees;
    } else {
        std::cout << "Fees cannot be negative!" << std::endl;
    }
}