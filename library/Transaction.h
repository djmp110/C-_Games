#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "Book.h"
#include "Patron.h"

class Transaction {
private:
    Book book;
    Patron patron;
    std::string Activity;
    std::string Date;

public:
    Transaction(const Book& book,
                const Patron& patron,
                std::string activity,
                std::string date);

    Book get_Book() const;
    Patron get_Patron() const;
    std::string getActivity() const;
    std::string getDate() const;

    // print it on screen
    void displayTransaction() const;
};

#endif