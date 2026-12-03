#include "Library.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <fstream>

// static member definitions. these are the files on disk.
const std::string Library::BOOKS_FILE        = "books.txt";
const std::string Library::PATRONS_FILE      = "patrons.txt";
const std::string Library::TRANSACTIONS_FILE = "transactions.txt";

Library::Library() {
    // nothing, empty vectors to start
}

// ---------- helpers ----------

// escape '|' and '\' so a title/author containing them won't break the file.
// '|'  -> '\p'   (p for pipe)
// '\'  -> '\\'
std::string Library::escapeField(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '|') out += "\\p";
        else out += c;
    }
    return out;
}

// split a line on '|', undoing the escapes above.
std::vector<std::string> Library::splitLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string current;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '\\' && i + 1 < line.size()) {
            char next = line[i + 1];
            if (next == '\\')      { current += '\\'; ++i; }
            else if (next == 'p')  { current += '|';  ++i; }
            else                   { current += c; }
        }
        else if (c == '|') {
            fields.push_back(current);
            current.clear();
        }
        else {
            current += c;
        }
    }
    fields.push_back(current);   // last piece
    return fields;
}

// ---------- load ----------

void Library::loadFromFiles() {

    // clear so calling twice doesn't duplicate
    books.clear();
    patrons.clear();
    transactions.clear();

    // ---- books ----
    {
        std::ifstream in(BOOKS_FILE);
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                std::vector<std::string> f = splitLine(line);
                if (f.size() != 6) continue;         // bad line, skip

                std::string isbn   = f[0];
                std::string title  = f[1];
                std::string author = f[2];
                std::string date   = f[3];
                std::string genre  = f[4];
                bool checkedOut    = (f[5] == "1");

                Book b(isbn, title, author, date, genre, checkedOut);
                books.push_back(b);
            }
            std::cout << "Loaded " << books.size() << " books from " << BOOKS_FILE << std::endl;
        }
    }

    // ---- patrons ----
    {
        std::ifstream in(PATRONS_FILE);
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                std::vector<std::string> f = splitLine(line);
                if (f.size() != 3) continue;

                std::string username = f[0];
                std::string card     = f[1];
                int fees             = std::stoi(f[2]);

                Patron p(username, card, fees);
                patrons.push_back(p);
            }
            std::cout << "Loaded " << patrons.size() << " patrons from " << PATRONS_FILE << std::endl;
        }
    }

    // ---- transactions ----
    // we store only isbn + card + activity + date.
    // on load, look up the Book and Patron by isbn/card.
    {
        std::ifstream in(TRANSACTIONS_FILE);
        if (in.is_open()) {
            std::string line;
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                std::vector<std::string> f = splitLine(line);
                if (f.size() != 4) continue;

                std::string isbn     = f[0];
                std::string card     = f[1];
                std::string activity = f[2];
                std::string date     = f[3];

                auto b = std::find_if(books.begin(), books.end(),
                    [&isbn](const Book& x) { return x.get_ISBN() == isbn; });
                if (b == books.end()) continue;   // book gone, skip

                auto p = std::find_if(patrons.begin(), patrons.end(),
                    [&card](const Patron& x) { return x.getCardNumber() == card; });
                if (p == patrons.end()) continue; // patron gone, skip

                Transaction t(*b, *p, activity, date);
                transactions.push_back(t);
            }
            std::cout << "Loaded " << transactions.size() << " transactions from " << TRANSACTIONS_FILE << std::endl;
        }
    }
}

// ---------- save ----------

void Library::saveToFiles() const {

    // ---- books ----
    {
        std::ofstream out(BOOKS_FILE);
        for (const Book& b : books) {
            out << escapeField(b.get_ISBN())           << '|'
                << escapeField(b.get_Title())          << '|'
                << escapeField(b.get_Author())         << '|'
                << escapeField(b.get_Copyright_Date()) << '|'
                << escapeField(b.get_Genre())          << '|'
                << (b.get_Checked_out() ? "1" : "0")   << '\n';
        }
    }

    // ---- patrons ----
    {
        std::ofstream out(PATRONS_FILE);
        for (const Patron& p : patrons) {
            out << escapeField(p.getUsername())   << '|'
                << escapeField(p.getCardNumber()) << '|'
                << p.getOwedFees()                << '\n';
        }
    }

    // ---- transactions ----
    {
        std::ofstream out(TRANSACTIONS_FILE);
        for (const Transaction& t : transactions) {
            out << escapeField(t.get_Book().get_ISBN())        << '|'
                << escapeField(t.get_Patron().getCardNumber()) << '|'
                << escapeField(t.getActivity())                << '|'
                << escapeField(t.getDate())                    << '\n';
        }
    }
}

// true if we already have books loaded — used by main to decide
// whether to fall back to loadSampleBooks()
bool Library::hasBooks() const {
    return !books.empty();
}

// ---------- sample books (fallback if files are missing) ----------

void Library::loadSampleBooks() {

    // isbn, title, author, copyright date (dd/mm/yyyy), genre, checked_out
    std::vector<Book> starterBooks = {
        Book("9780131103627", "TheCProgrammingLanguage", "KernighanRitchie", "01/01/1988", "nonfiction", false),
        Book("9780201633610", "DesignPatterns",         "GammaHelm",        "01/01/1994", "nonfiction", false),
        Book("9780062316097", "Sapiens",                "Harari",           "01/01/2011", "nonfiction", false),
        Book("9780140449136", "Meditations",            "Aurelius",         "01/01/180",  "biography",  false),
        Book("9780743273565", "TheGreatGatsby",         "Fitzgerald",       "01/01/1925", "fiction",    false),
        Book("9780061120084", "ToKillAMockingbird",     "Lee",              "01/01/1960", "fiction",    false),
        Book("9780547928227", "TheHobbit",              "Tolkien",          "01/01/1937", "fiction",    false),
        Book("9780747532743", "HarryPotter1",           "Rowling",          "01/01/1997", "children",   false),
        Book("9780439708180", "HarryPotterStone",       "Rowling",          "01/01/1998", "children",   false),
        Book("9780439064873", "HarryPotterChamber",     "Rowling",          "01/01/1998", "children",   false),
        Book("9780316769488", "TheCatcherInTheRye",     "Salinger",         "01/01/1951", "fiction",    false),
        Book("9781501139154", "LeonardoDaVinci",        "Isaacson",         "01/01/2017", "biography",  false),
        Book("9780062641540", "TheScientist",           "Isaacson",         "01/01/2021", "biography",  false),
        Book("9781234567890", "TimeMagazine2024",       "TimeInc",          "01/01/2024", "periodical", false),
        Book("9781234567891", "NationalGeographic",     "NatGeo",           "01/01/2023", "periodical", false),
        Book("9780553380163", "ABriefHistoryOfTime",    "Hawking",          "01/01/1988", "nonfiction", false)
    };

    for (const Book& b : starterBooks) {
        addBook(b);
    }
    std::cout << "Sample books loaded: " << starterBooks.size() << std::endl;
}

// ---------- add ----------

void Library::addBook(const Book& book) {
    for (const Book& b : books) {
        if (b == book) {
            std::cout << "Error: Book already exists!" << std::endl;
            return;
        }
    }
    books.push_back(book);
}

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

// ---------- checkout / return ----------

void Library::checkOutBook(std::string ISBN, std::string cardNumber, std::string date) {

    auto it = std::find_if(books.begin(), books.end(),
        [&ISBN](const Book& b) { return b.get_ISBN() == ISBN; });

    if (it == books.end()) {
        std::cout << "Error: Book not found!" << std::endl;
        return;
    }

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

// ---------- queries ----------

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