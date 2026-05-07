#include "Patron.h"
#include <stdexcept>

Patron::Patron() {
    name = "";
    id = 0;
}

Patron::Patron(string n, int i) {
    name = n;
    id = i;
}

int Patron::getId() const {
    return id;
}

string Patron::getName() const {
    return name;
}

void Patron::borrowBook(Book* b) {
    borrowedBooks.push_back(b);
}

void Patron::returnBook(Book* b) {
    for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it) {
        if (*it == b) {
            borrowedBooks.erase(it);
            return;
        }
    }

    throw runtime_error("Book was not borrowed by this patron.");
}

void Patron::displayPatron() const {
    cout << "Patron ID: " << id << " | Name: " << name << endl;

    if (borrowedBooks.empty()) {
        cout << "Borrowed Books: None" << endl;
    } else {
        cout << "Borrowed Books:" << endl;
        for (Book* book : borrowedBooks) {
            cout << "- " << book->getTitle() << endl;
        }
    }
}

bool Patron::operator==(const Patron& other) const {
    return id == other.id;
}

ostream& operator<<(ostream& os, const Patron& p) {
    os << "ID: " << p.id << ", Name: " << p.name;
    return os;
}