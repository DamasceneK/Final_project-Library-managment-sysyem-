#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
using namespace std;

enum class Genre {
    Fiction,
    NonFiction,
    Mystery,
    Science,
    Biography
};

enum class BookStatus {
    Available,
    CheckedOut
};

string genreToString(Genre genre);
Genre stringToGenre(const string& genre);
string statusToString(BookStatus status);

class Book {
protected:
    string title;
    string author;
    Genre genre;
    BookStatus status;

public:
    Book(string t, string a, Genre g);
    virtual ~Book() = default;

    virtual void displayInfo() const;

    string getTitle() const;
    string getAuthor() const;
    Genre getGenre() const;
    BookStatus getStatus() const;

    void setStatus(BookStatus s);

    bool operator==(const Book& other) const;
    friend ostream& operator<<(ostream& os, const Book& b);
};

#endif