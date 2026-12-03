#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

class Book {
private:
    std::string ISBN;
    std::string Title;
    std::string Author;
    int Copyright_Date;
    std::string Genre;
    bool Checked_out;

public:
    Book();  // empty book, do nothing
    Book(std::string isbn,
         std::string title,
         std::string author,
         int copyright_date,
         std::string genre,
         bool checked_out = false);

    // getters, just return member
    std::string get_ISBN() const;
    std::string get_Title() const;
    std::string get_Author() const;
    int get_Copyright_Date() const;
    std::string get_Genre() const;
    bool get_Checked_out() const;

    void check_out_book();
    void check_in_book();

    // two books are same if same ISBN, that's the rule
    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;

    // print title/author/isbn/genre each on own line
    friend std::ostream& operator<<(std::ostream& out, const Book& book);
};

#endif