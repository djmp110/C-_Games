#include "librarian.h"   // was "User.h" before, that was broken

// empty user
User::User() {
    username = "";
    password = "";
    role = "Librarian";
}

// make user with info
User::User(string username, string password, string role) {
    this->username = username;
    this->password = password;
    this->role = role;
}

// getters
string User::getUsername() const { return username; }
string User::getPassword() const { return password; }
string User::getRole() const { return role; }

// true only if both match
bool User::login(string username, string password) const {
    return this->username == username &&
           this->password == password;
}

// print user stuff
void User::displayUser() const {
    cout << "Username: " << username << endl;
    cout << "Role: " << role << endl;
}