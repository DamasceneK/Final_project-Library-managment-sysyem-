#ifndef PATRON_H
#define PATRON_H

#include <iostream>
#include <string>
#include <vector>
#include "Book.h"

using namespace std;

class Patron {
private:
    string name;
    int id;
    vector<Book*> borrowedBooks;

public:
    Patron();
    Patron(string n, int i);

    int getId() const;
    string getName() const;

    void borrowBook(Book* b);
    void returnBook(Book* b);
    void displayPatron() const;

    bool operator==(const Patron& other) const;
    friend ostream& operator<<(ostream& os, const Patron& p);
};

#endif