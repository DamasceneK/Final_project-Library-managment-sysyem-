#include "PrintedBook.h"

PrintedBook::PrintedBook(string t, string a, Genre g, int pages)
    : Book(t, a, g) {
    pageCount = pages;
}

void PrintedBook::displayInfo() const {
    cout << "[Printed Book] Title: " << title
         << " | Author: " << author
         << " | Genre: " << genreToString(genre)
         << " | Pages: " << pageCount
         << " | Status: " << statusToString(status) << endl;
}

int PrintedBook::getPageCount() const {
    return pageCount;
}