#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

class User {
private:
    string username;
    string password;
    string role;

public:
    User();
    User(string username, string password, string role);

    string getUsername() const;
    string getPassword() const;
    string getRole() const;

    // check user + pass match this user
    bool login(string username, string password) const;

    // print user info, mostly for debug
    void displayUser() const;
};

#endif