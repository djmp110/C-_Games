#include <iostream>
#include <string>
#include "Library.h"
#include "librarian.h"

// ask user to pick genre from menu, keep asking till valid
std::string askGenre() {
    static const std::string genres[5] = {
        "fiction",
        "nonfiction",
        "periodical",
        "biography",
        "children"
    };

    int choice;
    std::cout << "Choose genre:\n"
              << "1. fiction\n"
              << "2. nonfiction\n"
              << "3. periodical\n"
              << "4. biography\n"
              << "5. children\n"
              << "Your choice: ";
    std::cin >> choice;

    while (choice < 1 || choice > 5) {
        std::cout << "Choose number 1 to 5: ";
        std::cin >> choice;
    }
    return genres[choice - 1];
}

int main() {

    // hardcoded librarian login
    User librarian("admin", "admin123", "Librarian");

    std::string u, p;
    std::cout << "===== LOGIN =====\n";
    std::cout << "Username: "; std::cin >> u;
    std::cout << "Password: "; std::cin >> p;

    if (!librarian.login(u, p)) {
        std::cout << "Wrong login. Bye.\n";
        return 0;
    }
    std::cout << "Welcome, " << librarian.getUsername()
              << " (" << librarian.getRole() << ")\n";

    Library library;

    // load the starter books, they live in Library now, not here
    library.loadSampleBooks();

    int user_choice = -1;

    while (user_choice != 0) {
        std::cout << "\n_________________________________________" << std::endl;
        std::cout << "Gikondo Campus Library Management System"   << std::endl;
        std::cout << "_________________________________________" << std::endl;
        std::cout << "1.  Add New Book"                 << std::endl;
        std::cout << "2.  Register Patron"              << std::endl;
        std::cout << "3.  Check out Book"               << std::endl;
        std::cout << "4.  Check in Book"                << std::endl;
        std::cout << "5.  Show all Books"               << std::endl;
        std::cout << "6.  Show all Patrons"             << std::endl;
        std::cout << "7.  List books by genre"          << std::endl;
        std::cout << "8.  Search a book"                << std::endl;
        std::cout << "9.  Show transaction history"     << std::endl;
        std::cout << "10. Show patrons who owe fees"    << std::endl;
        std::cout << "0.  Close app"                    << std::endl;
        std::cout << "Your choice: ";
        std::cin >> user_choice;

        if (user_choice == 1) {
            std::string isbn, title, author, genre;
            int date;
            std::cout << "Enter ISBN: ";            std::cin >> isbn;
            std::cout << "Enter title: ";           std::cin >> title;
            std::cout << "Enter author: ";          std::cin >> author;
            std::cout << "Enter copyright date: ";  std::cin >> date;
            genre = askGenre();
            Book book(isbn, title, author, date, genre);
            library.addBook(book);
        }
        else if (user_choice == 2) {
            std::string username, card;
            int fees;
            std::cout << "Enter username: ";    std::cin >> username;
            std::cout << "Enter card number: "; std::cin >> card;
            std::cout << "Enter owed fees: ";   std::cin >> fees;
            Patron patron(username, card, fees);
            library.addPatron(patron);
        }
        else if (user_choice == 3) {
            std::string isbn, card, date;
            std::cout << "Enter ISBN: ";        std::cin >> isbn;
            std::cout << "Enter card number: "; std::cin >> card;
            std::cout << "Enter date: ";        std::cin >> date;
            library.checkOutBook(isbn, card, date);
        }
        else if (user_choice == 4) {
            std::string isbn, card, date;
            std::cout << "Enter ISBN: ";        std::cin >> isbn;
            std::cout << "Enter card number: "; std::cin >> card;
            std::cout << "Enter date: ";        std::cin >> date;
            library.returnBook(isbn, card, date);
        }
        else if (user_choice == 5) {
            library.displayBooks();
        }
        else if (user_choice == 6) {
            library.displayPatrons();
        }
        else if (user_choice == 7) {
            std::string g = askGenre();
            library.displayBooksByGenre(g);
        }
        else if (user_choice == 8) {
            std::string kw;
            std::cout << "Enter search keyword (isbn / title / author): ";
            std::cin >> kw;
            library.searchBook(kw);
        }
        else if (user_choice == 9) {
            library.displayTransactions();
        }
        else if (user_choice == 10) {
            std::vector<std::string> names = library.getPatronsWithFees();
            std::cout << "\n===== PATRONS WHO OWE FEES =====" << std::endl;
            if (names.empty()) {
                std::cout << "(nobody owe, good)" << std::endl;
            } else {
                for (const std::string& n : names) {
                    std::cout << "- " << n << std::endl;
                }
            }
        }
        else if (user_choice == 0) {
            std::cout << "Closing app... bye" << std::endl;
        }
        else {
            std::cout << "Invalid choice, try again." << std::endl;
        }
    }

    return 0;
}