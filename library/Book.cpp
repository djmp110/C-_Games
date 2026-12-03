#include "Book.h"

// empty book, safe defaults
Book::Book() {
    ISBN = "";
    Title = "";
    Author = "";
    Copyright_Date = "";
    Genre = "";
    Checked_out = false;
}

// normal ctor, put all the info in
Book::Book(std::string isbn, std::string title, std::string author,
           std::string copyright_date, std::string genre, bool checked_out) {
    ISBN = isbn;
    Title = title;
    Author = author;
    Copyright_Date = copyright_date;
    Genre = genre;
    Checked_out = checked_out;
}

// getters, simple
std::string Book::get_ISBN() const { return ISBN; }
std::string Book::get_Title() const { return Title; }
std::string Book::get_Author() const { return Author; }
std::string Book::get_Copyright_Date() const { return Copyright_Date; }
std::string Book::get_Genre() const { return Genre; }
bool Book::get_Checked_out() const { return Checked_out; }

// check out only if not out already
void Book::check_out_book() {
    if (Checked_out == false) {
        Checked_out = true;
        std::cout << "Book checked out successfully!\n";
    } else {
        std::cout << "This book is already checked out.\n";
    }
}

// check in only if it was out
void Book::check_in_book() {
    if (Checked_out == true) {
        Checked_out = false;
        std::cout << "Book checked in successfully!\n";
    } else {
        std::cout << "This book is already available.\n";
    }
}

// ISBN is unique, compare that
bool Book::operator==(const Book& other) const {
    return ISBN == other.ISBN;
}

bool Book::operator!=(const Book& other) const {
    return ISBN != other.ISBN;
}

// print the book, 4 lines like task ask
std::ostream& operator<<(std::ostream& out, const Book& book) {
    out << "Title: "  << book.Title  << "\n";
    out << "Author: " << book.Author << "\n";
    out << "ISBN: "   << book.ISBN   << "\n";
    out << "Genre: "  << book.Genre  << "\n";
    return out;
}