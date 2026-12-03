#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    std::string ISBN;
    std::string Title;
    std::string Author;
    std::string Copyright_Date;   // was int, now string "dd/mm/yyyy"
    std::string Genre;
    bool Checked_out;

public:
    Book();  // empty book, safe defaults
    Book(std::string isbn,
         std::string title,
         std::string author,
         std::string copyright_date,   // was int
         std::string genre,
         bool checked_out = false);

    // getters
    std::string get_ISBN() const;
    std::string get_Title() const;
    std::string get_Author() const;
    std::string get_Copyright_Date() const;   // was int
    std::string get_Genre() const;
    bool get_Checked_out() const;

    void check_out_book();
    void check_in_book();

    // two books same if same ISBN
    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;

    // print title/author/isbn/genre on separate lines like task say
    friend std::ostream& operator<<(std::ostream& out, const Book& book);
};

#endif