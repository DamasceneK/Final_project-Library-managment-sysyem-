#include "EBook.h"

EBook::EBook(string t, string a, Genre g, double size)
    : Book(t, a, g) {
    fileSizeMB = size;
}

void EBook::displayInfo() const {
    cout << "[EBook] Title: " << title
         << " | Author: " << author
         << " | Genre: " << genreToString(genre)
         << " | File Size: " << fileSizeMB << " MB"
         << " | Status: " << statusToString(status) << endl;
}

double EBook::getFileSize() const {
    return fileSizeMB;
}