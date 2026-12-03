#ifndef PATRON_H
#define PATRON_H

#include <string>

class Patron {
private:
    std::string username;
    std::string cardNumber;
    int owedFees;

public:
    Patron();
    Patron(std::string username, std::string cardNumber, int owedFees = 0);

    std::string getUsername() const;
    std::string getCardNumber() const;
    int getOwedFees() const;

    // true if owed fees > 0
    bool owesFees() const;

    // no negative fees please
    void setFees(int fees);
};

#endif