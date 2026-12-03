#include "Transaction.h"
#include <iostream>

Transaction::Transaction(const Book& book, const Patron& patron,
                         std::string activity, std::string date)
    : book(book), patron(patron), Activity(activity), Date(date) {}

// getters, just return
Book Transaction::get_Book() const { return book; }
Patron Transaction::get_Patron() const { return patron; }
std::string Transaction::getActivity() const { return Activity; }
std::string Transaction::getDate() const { return Date; }

// one record, print everything
void Transaction::displayTransaction() const {
    std::cout << "Book     : " << book.get_Title()    << std::endl;
    std::cout << "Patron   : " << patron.getUsername() << std::endl;
    std::cout << "Activity : " << Activity            << std::endl;
    std::cout << "Date     : " << Date                << std::endl;
}