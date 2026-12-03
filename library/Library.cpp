#include "Library.h"
#include <iostream>
#include <algorithm>
#include <cctype>   // for tolower

Library::Library() {
    // nothing, empty vectors to start
}

// put some books in library so app is not empty when user login first time.
// this vector live here in Library, not in main, that way main stay clean.
void Library::loadSampleBooks() {

    // isbn, title, author, copyright, genre, checked_out
    std::vector<Book> starterBooks = {

        Book("9780131103627", "TheCProgrammingLanguage", "KernighanRitchie", 1988, "nonfiction", false),
        Book("9780201633610", "DesignPatterns",         "GammaHelm",        1994, "nonfiction", false),
        Book("9780062316097", "Sapiens",                "Harari",           2011, "nonfiction", false),
        Book("9780140449136", "Meditations",            "Aurelius",         180,  "biography",  false),
        Book("9780743273565", "TheGreatGatsby",         "Fitzgerald",       1925, "fiction",    false),
        Book("9780061120084", "ToKillAMockingbird",     "Lee",              1960, "fiction",    false),
        Book("9780547928227", "TheHobbit",              "Tolkien",          1937, "fiction",    false),
        Book("9780747532743", "HarryPotter1",           "Rowling",          1997, "children",   false),
        Book("9780439708180", "HarryPotterStone",       "Rowling",          1998, "children",   false),
        Book("9780439064873", "HarryPotterChamber",     "Rowling",          1998, "children",   false),
        Book("9780316769488", "TheCatcherInTheRye",     "Salinger",         1951, "fiction",    false),
        Book("9781501139154", "LeonardoDaVinci",        "Isaacson",         2017, "biography",  false),
        Book("9780062641540", "TheScientist",           "Isaacson",         2021, "biography",  false),
        Book("9781234567890", "TimeMagazine2024",       "TimeInc",          2024, "periodical", false),
        Book("9781234567891", "NationalGeographic",     "NatGeo",           2023, "periodical", false),
        Book("9780553380163", "ABriefHistoryOfTime",    "Hawking",          1988, "nonfiction", false)
    };

    // go through each one and push, still use addBook so dup check still runs
    for (const Book& b : starterBooks) {
        addBook(b);
    }
    std::cout << "\nSample books loaded: " << starterBooks.size() << std::endl;
}

// add book, but check not already there first
void Library::addBook(const Book& book) {
    for (const Book& b : books) {
        if (b == book) {
            std::cout << "Error: Book already exists!" << std::endl;
            return;
        }
    }
    books.push_back(book);
}

// add patron, but no double card number
void Library::addPatron(const Patron& patron) {
    for (const Patron& p : patrons) {
        if (p.getCardNumber() == patron.getCardNumber()) {
            std::cout << "Error: Patron already registered!" << std::endl;
            return;
        }
    }
    patrons.push_back(patron);
    std::cout << "Patron registered successfully!" << std::endl;
}

void Library::checkOutBook(std::string ISBN, std::string cardNumber, std::string date) {

    // find the book
    auto it = std::find_if(books.begin(), books.end(),
        [&ISBN](const Book& b) { return b.get_ISBN() == ISBN; });

    if (it == books.end()) {
        std::cout << "Error: Book not found!" << std::endl;
        return;
    }

    // find the patron
    auto patron = std::find_if(patrons.begin(), patrons.end(),
        [&cardNumber](const Patron& p) { return p.getCardNumber() == cardNumber; });

    if (patron == patrons.end()) {
        std::cout << "Error: Patron not registered!" << std::endl;
        return;
    }

    if (patron->owesFees()) {
        std::cout << "Error: Patron owes library fees!" << std::endl;
        return;
    }

    if (it->get_Checked_out()) {
        std::cout << "Error: Book is already borrowed!" << std::endl;
        return;
    }

    it->check_out_book();

    Transaction transaction(*it, *patron, "Check Out", date);
    transactions.push_back(transaction);

    std::cout << "Book borrowed successfully!" << std::endl;
}

void Library::returnBook(std::string ISBN, std::string cardNumber, std::string date) {

    auto book = std::find_if(books.begin(), books.end(),
        [&ISBN](const Book& b) { return b.get_ISBN() == ISBN; });

    auto patron = std::find_if(patrons.begin(), patrons.end(),
        [&cardNumber](const Patron& p) { return p.getCardNumber() == cardNumber; });

    if (book == books.end()) {
        std::cout << "Error: Book not found!" << std::endl;
        return;
    }

    if (patron == patrons.end()) {
        std::cout << "Error: Patron not registered!" << std::endl;
        return;
    }

    if (!book->get_Checked_out()) {
        std::cout << "Error: Book is not currently borrowed!" << std::endl;
        return;
    }

    // check who has it last, from transaction history
    bool borrowedByPatron = false;
    for (const Transaction& t : transactions) {
        if (t.get_Book().get_ISBN() == ISBN &&
            t.get_Patron().getCardNumber() == cardNumber) {
            borrowedByPatron = (t.getActivity() == "Check Out");
        }
    }

    if (!borrowedByPatron) {
        std::cout << "Error: This patron did not borrow this book!" << std::endl;
        return;
    }

    book->check_in_book();

    Transaction transaction(*book, *patron, "Check In", date);
    transactions.push_back(transaction);

    std::cout << "Book returned successfully!" << std::endl;
}

std::vector<std::string> Library::getPatronsWithFees() const {
    std::vector<std::string> names;
    for (const Patron& patron : patrons) {
        if (patron.owesFees()) {
            names.push_back(patron.getUsername());
        }
    }
    return names;
}

void Library::displayBooks() const {
    std::cout << "\n===== LIBRARY BOOKS =====" << std::endl;
    if (books.empty()) {
        std::cout << "(no books yet)" << std::endl;
        return;
    }
    for (const Book& book : books) {
        std::cout << book;
        std::cout << "-------------------" << std::endl;
    }
}

void Library::displayPatrons() const {
    std::cout << "\n===== LIBRARY PATRONS =====" << std::endl;
    if (patrons.empty()) {
        std::cout << "(no patrons yet)" << std::endl;
        return;
    }
    for (const Patron& patron : patrons) {
        std::cout << "Username : " << patron.getUsername()   << std::endl;
        std::cout << "Card     : " << patron.getCardNumber() << std::endl;
        std::cout << "Fees     : " << patron.getOwedFees()   << std::endl;
        std::cout << "-------------------" << std::endl;
    }
}

void Library::displayTransactions() const {
    std::cout << "\n===== TRANSACTION HISTORY =====" << std::endl;
    if (transactions.empty()) {
        std::cout << "(no transactions yet)" << std::endl;
        return;
    }
    for (const Transaction& transaction : transactions) {
        transaction.displayTransaction();
        std::cout << "-------------------" << std::endl;
    }
}

void Library::displayBooksByGenre(const std::string& genre) const {
    std::cout << "\n===== BOOKS IN GENRE: " << genre << " =====" << std::endl;
    bool found = false;
    for (const Book& b : books) {
        if (b.get_Genre() == genre) {
            std::cout << b;
            std::cout << "-------------------" << std::endl;
            found = true;
        }
    }
    if (!found) {
        std::cout << "(no books in this genre)" << std::endl;
    }
}

void Library::searchBook(const std::string& keyword) const {

    // lowercase keyword once, so compare lower to lower
    std::string key = keyword;
    std::transform(key.begin(), key.end(), key.begin(), ::tolower);

    std::cout << "\n===== SEARCH RESULTS FOR: " << keyword << " =====" << std::endl;

    bool found = false;
    for (const Book& b : books) {
        std::string isbn   = b.get_ISBN();
        std::string title  = b.get_Title();
        std::string author = b.get_Author();
        std::transform(isbn.begin(),   isbn.end(),   isbn.begin(),   ::tolower);
        std::transform(title.begin(),  title.end(),  title.begin(),  ::tolower);
        std::transform(author.begin(), author.end(), author.begin(), ::tolower);

        if (isbn.find(key)   != std::string::npos ||
            title.find(key)  != std::string::npos ||
            author.find(key) != std::string::npos) {
            std::cout << b;
            std::cout << "-------------------" << std::endl;
            found = true;
        }
    }
    if (!found) {
        std::cout << "(nothing match that)" << std::endl;
    }
}