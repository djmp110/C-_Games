#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <string>
#include "Book.h"
#include "Patron.h"
#include "Transaction.h"

class Library {
private:
    std::vector<Book> books;
    std::vector<Patron> patrons;
    std::vector<Transaction> transactions;

public:
    Library();

    // NEW: fill the library with some starter books so app not empty
    void loadSampleBooks();

    void addBook(const Book& book);
    void addPatron(const Patron& patron);

    void checkOutBook(std::string ISBN, std::string cardNumber, std::string date);
    void returnBook (std::string ISBN, std::string cardNumber, std::string date);

    std::vector<std::string> getPatronsWithFees() const;

    void displayBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;

    // list books of one genre
    void displayBooksByGenre(const std::string& genre) const;

    // search by isbn / title / author keyword
    void searchBook(const std::string& keyword) const;
};

#endif