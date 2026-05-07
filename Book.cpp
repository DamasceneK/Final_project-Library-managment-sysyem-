#include "Book.h"
#include <stdexcept>

Book::Book(string t, string a, Genre g) {
    title = t;
    author = a;
    genre = g;
    status = BookStatus::Available;
}

void Book::displayInfo() const {
    cout << "Title: " << title
         << " | Author: " << author
         << " | Genre: " << genreToString(genre)
         << " | Status: " << statusToString(status) << endl;
}

string Book::getTitle() const {
    return title;
}

string Book::getAuthor() const {
    return author;
}

Genre Book::getGenre() const {
    return genre;
}

BookStatus Book::getStatus() const {
    return status;
}

void Book::setStatus(BookStatus s) {
    status = s;
}

bool Book::operator==(const Book& other) const {
    return title == other.title && author == other.author;
}

ostream& operator<<(ostream& os, const Book& b) {
    os << b.title << " by " << b.author;
    return os;
}

string genreToString(Genre genre) {
    switch (genre) {
        case Genre::Fiction: return "Fiction";
        case Genre::NonFiction: return "NonFiction";
        case Genre::Mystery: return "Mystery";
        case Genre::Science: return "Science";
        case Genre::Biography: return "Biography";
        default: return "Unknown";
    }
}

Genre stringToGenre(const string& genre) {
    if (genre == "Fiction") return Genre::Fiction;
    if (genre == "NonFiction") return Genre::NonFiction;
    if (genre == "Mystery") return Genre::Mystery;
    if (genre == "Science") return Genre::Science;
    if (genre == "Biography") return Genre::Biography;

    throw invalid_argument("Invalid genre entered.");
}

string statusToString(BookStatus status) {
    if (status == BookStatus::Available) {
        return "Available";
    }
    return "Checked Out";
}