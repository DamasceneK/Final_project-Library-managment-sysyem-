#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <map>
#include <string>
#include "Book.h"
#include "EBook.h"
#include "PrintedBook.h"
#include "Patron.h"
#include "Transaction.h"

using namespace std;

class Library {
private:
    vector<Book*> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    Book* findBookByTitle(const string& title);
    Patron* findPatronById(int id);

public:
    ~Library();

    void loadData();
    void saveData();

    void addBook(Book* b);
    void addPatron(const Patron& p);

    void checkoutBook(int patronId, string title);
    void returnBook(int patronId, string title);

    void displayBooks() const;
    void displayPatrons() const;

    void searchByAuthor(const string& author) const;
    void searchByGenre(Genre genre) const;
};

#endif