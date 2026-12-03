#include <iostream>
#include <string>
#include <limits>
#include <ctime>
#include "Library.h"
#include "librarian.h"

// ------------------------------------------------------------------
// input helpers
// ------------------------------------------------------------------

// read a non-empty line, spaces allowed. used for title/author/isbn.
static std::string readLine(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "Cannot be empty, try again.\n";
    }
}

static int readInt(const std::string& prompt) {
    int x;
    while (true) {
        std::cout << prompt;
        if (std::cin >> x) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return x;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Not a number, try again.\n";
    }
}

// read day/month/year, validate ranges, reject future dates.
// returns year; day and month set by reference.
static int readValidDate(int& day, int& month) {

    // today, from the system clock
    std::time_t now = std::time(0);
    std::tm* today  = std::localtime(&now);
    int todayYear  = today->tm_year + 1900;
    int todayMonth = today->tm_mon  + 1;
    int todayDay   = today->tm_mday;

    while (true) {
        day   = readInt("Enter day (1-31): ");
        month = readInt("Enter month (1-12): ");
        int year = readInt("Enter year: ");

        if (month < 1 || month > 12) {
            std::cout << "Bad month, must be 1 to 12. Try again.\n";
            continue;
        }
        if (day < 1 || day > 31) {
            std::cout << "Bad day, must be 1 to 31. Try again.\n";
            continue;
        }
        // quick per-month day limit. not leap-year accurate, good enough.
        if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
            std::cout << "That month only has 30 days. Try again.\n";
            continue;
        }
        if (month == 2 && day > 29) {
            std::cout << "February has at most 29 days. Try again.\n";
            continue;
        }
        // future? reject
        if (year > todayYear ||
            (year == todayYear && month > todayMonth) ||
            (year == todayYear && month == todayMonth && day > todayDay)) {
            std::cout << "Date cannot be in the future (today is "
                      << todayDay << "/" << todayMonth << "/" << todayYear
                      << "). Try again.\n";
            continue;
        }
        return year;
    }
}

// ask user to pick genre from menu. loops on bad input.
static std::string askGenre() {
    static const std::string genres[5] = {
        "fiction",
        "nonfiction",
        "periodical",
        "biography",
        "children"
    };

    std::cout << "Choose genre:\n"
              << "1. fiction\n"
              << "2. nonfiction\n"
              << "3. periodical\n"
              << "4. biography\n"
              << "5. children\n";

    while (true) {
        int choice = readInt("Your choice: ");
        if (choice >= 1 && choice <= 5) {
            return genres[choice - 1];
        }
        std::cout << "Choose number 1 to 5.\n";
    }
}

static std::string makeDateString(int day, int month, int year) {
    return std::to_string(day) + "/" +
           std::to_string(month) + "/" +
           std::to_string(year);
}

// main


int main() {

    // hardcoded librarian login for now
    User librarian("admin", "admin123", "Librarian");

    std::cout << "===== LOGIN =====\n";
    std::string u = readLine("Username: ");
    std::string p = readLine("Password: ");

    if (!librarian.login(u, p)) {
        std::cout << "Wrong login. Bye.\n";
        return 0;
    }
    std::cout << "Welcome, " << librarian.getUsername()
              << " (" << librarian.getRole() << ")\n";

    Library library;
    library.loadFromFiles();
    if (!library.hasBooks()) {
    library.loadSampleBooks();
    }

    int user_choice = -1;

    while (user_choice != 0) {
        std::cout << "\n_________________________________________\n";
        std::cout << "Gikondo Campus Library Management System\n";
        std::cout << "_________________________________________\n";
        std::cout << "1.  Add New Book\n";
        std::cout << "2.  Register Patron\n";
        std::cout << "3.  Check out Book\n";
        std::cout << "4.  Check in Book\n";
        std::cout << "5.  Show all Books\n";
        std::cout << "6.  Show all Patrons\n";
        std::cout << "7.  List books by genre\n";
        std::cout << "8.  Search a book\n";
        std::cout << "9.  Show transaction history\n";
        std::cout << "10. Show patrons who owe fees\n";
        std::cout << "0.  Close app\n";

        user_choice = readInt("Your choice: ");

        if (user_choice == 1){
        // add book: title/author allow spaces, date entered as day/month/year
            std::string isbn   = readLine("Enter ISBN: ");
            std::string title  = readLine("Enter title: ");
            std::string author = readLine("Enter author: ");
            int day, month;
            int year = readValidDate(day, month);

    // build "dd/mm/yyyy" for the Book
            std::string date = std::to_string(day) + "/" +
            std::to_string(month) + "/" +
            std::to_string(year);

            std::string genre = askGenre();

            Book book(isbn, title, author, date, genre);
            library.addBook(book);
           std::cout << "Book added successfully!\n";
        }
        else if (user_choice == 2) {
            std::string username = readLine("Enter username: ");
            std::string card     = readLine("Enter card number: ");
            int fees             = readInt("Enter owed fees: ");
            Patron patron(username, card, fees);
            library.addPatron(patron);
        }
        else if (user_choice == 3) {
            std::string isbn = readLine("Enter ISBN: ");
            std::string card = readLine("Enter card number: ");

    // ask for day/month/year and validate, same as when adding a book
            int day, month;
            int year = readValidDate(day, month);
            std::string date = makeDateString(day, month, year);
            library.checkOutBook(isbn, card, date);
        }
        else if (user_choice == 4) {
            std::string isbn = readLine("Enter ISBN: ");
            std::string card = readLine("Enter card number: ");
            int day, month;
            int year = readValidDate(day, month);
            std::string date = makeDateString(day, month, year);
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
            std::string kw = readLine("Enter search keyword (isbn / title / author): ");
            library.searchBook(kw);
        }
        else if (user_choice == 9) {
            library.displayTransactions();
        }
        else if (user_choice == 10) {
            std::vector<std::string> names = library.getPatronsWithFees();
            std::cout << "\n===== PATRONS WHO OWE FEES =====\n";
            if (names.empty()) {
                std::cout << "(nobody owe, good)\n";
            } else {
                for (const std::string& n : names) {
                    std::cout << "- " << n << "\n";
                }
            }
        }
        else if (user_choice == 0) {
            std::cout << "Closing app... bye\n";
        }
        else {
            std::cout << "Invalid choice, try again.\n";
        }
    }

    library.saveToFiles();

    return 0;
}