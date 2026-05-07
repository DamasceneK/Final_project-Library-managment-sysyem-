#include "Library.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

Library::~Library() {
    for (Book* book : books) {
        delete book;
    }
}

Book* Library::findBookByTitle(const string& title) {
    for (Book* book : books) {
        if (book->getTitle() == title) {
            return book;
        }
    }

    return nullptr;
}

Patron* Library::findPatronById(int id) {
    for (Patron& patron : patrons) {
        if (patron.getId() == id) {
            return &patron;
        }
    }

    return nullptr;
}

void Library::loadData() {
    ifstream bookFile("books.txt");

    if (!bookFile) {
        throw runtime_error("Failed to open books.txt file.");
    }

    string line;

    while (getline(bookFile, line)) {
        stringstream ss(line);
        string genreStr, title, author, type, detail;

        getline(ss, genreStr, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, type, ',');
        getline(ss, detail, ',');

        Genre genre = stringToGenre(genreStr);

        if (type == "EBook") {
            double size = stod(detail);
            books.push_back(new EBook(title, author, genre, size));
        } else if (type == "Printed") {
            int pages = stoi(detail);
            books.push_back(new PrintedBook(title, author, genre, pages));
        }
    }

    bookFile.close();

    ifstream patronFile("patrons.txt");

    if (!patronFile) {
        throw runtime_error("Failed to open patrons.txt file.");
    }

    while (getline(patronFile, line)) {
        stringstream ss(line);
        string idStr, name;

        getline(ss, idStr, ',');
        getline(ss, name, ',');

        int id = stoi(idStr);
        patrons.push_back(Patron(name, id));
    }

    patronFile.close();
}

void Library::saveData() {
    ofstream transactionFile("transactions.txt", ios::app);

    if (!transactionFile) {
        throw runtime_error("Failed to open transactions.txt file.");
    }

    for (Transaction& transaction : transactions) {
        transactionFile << transaction.toFileString() << endl;
    }

    transactionFile.close();
}

void Library::addBook(Book* b) {
    books.push_back(b);
}

void Library::addPatron(const Patron& p) {
    patrons.push_back(p);
}

void Library::checkoutBook(int patronId, string title) {
    Patron* patron = findPatronById(patronId);
    Book* book = findBookByTitle(title);

    if (patron == nullptr) {
        throw runtime_error("Invalid patron ID.");
    }

    if (book == nullptr) {
        throw runtime_error("Book was not found.");
    }

    if (book->getStatus() == BookStatus::CheckedOut) {
        throw runtime_error("Book is already checked out.");
    }

    book->setStatus(BookStatus::CheckedOut);
    patron->borrowBook(book);

    Transaction transaction(patronId, title, "Checkout");
    transactions.push_back(transaction);

    cout << "Book checked out successfully." << endl;
}

void Library::returnBook(int patronId, string title) {
    Patron* patron = findPatronById(patronId);
    Book* book = findBookByTitle(title);

    if (patron == nullptr) {
        throw runtime_error("Invalid patron ID.");
    }

    if (book == nullptr) {
        throw runtime_error("Book was not found.");
    }

    if (book->getStatus() == BookStatus::Available) {
        throw runtime_error("Book is already available.");
    }

    book->setStatus(BookStatus::Available);
    patron->returnBook(book);

    Transaction transaction(patronId, title, "Return");
    transactions.push_back(transaction);

    cout << "Book returned successfully." << endl;
}

void Library::displayBooks() const {
    cout << "\n--- All Books ---" << endl;

    for (const Book* book : books) {
        book->displayInfo();
    }
}

void Library::displayPatrons() const {
    cout << "\n--- All Patrons ---" << endl;

    for (const Patron& patron : patrons) {
        patron.displayPatron();
        cout << endl;
    }
}

void Library::searchByAuthor(const string& author) const {
    bool found = false;

    cout << "\n--- Search Results by Author ---" << endl;

    for (const Book* book : books) {
        if (book->getAuthor() == author) {
            book->displayInfo();
            found = true;
        }
    }

    if (!found) {
        cout << "No books found by that author." << endl;
    }
}

void Library::searchByGenre(Genre genre) const {
    bool found = false;

    cout << "\n--- Search Results by Genre ---" << endl;

    for (const Book* book : books) {
        if (book->getGenre() == genre) {
            book->displayInfo();
            found = true;
        }
    }

    if (!found) {
        cout << "No books found in that genre." << endl;
    }
}