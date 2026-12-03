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

    // file paths — private so main doesn't touch them
    static const std::string BOOKS_FILE;
    static const std::string PATRONS_FILE;
    static const std::string TRANSACTIONS_FILE;

    // helper: escape '|' inside a field so it doesn't break parsing
    static std::string escapeField(const std::string& s);
    // helper: split a line on '|'
    static std::vector<std::string> splitLine(const std::string& line);

public:
    Library();

    // load from disk. call once at startup.
    void loadFromFiles();

    // save everything to disk. call before exit.
    void saveToFiles() const;

    // true if any books are loaded — used by main to decide
    // whether to fall back to loadSampleBooks()
    bool hasBooks() const;

    void loadSampleBooks();

    void addBook(const Book& book);
    void addPatron(const Patron& patron);

    void checkOutBook(std::string ISBN, std::string cardNumber, std::string date);
    void returnBook (std::string ISBN, std::string cardNumber, std::string date);

    std::vector<std::string> getPatronsWithFees() const;

    void displayBooks() const;
    void displayPatrons() const;
    void displayTransactions() const;

    void displayBooksByGenre(const std::string& genre) const;
    void searchBook(const std::string& keyword) const;
};

#endif