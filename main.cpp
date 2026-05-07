#include <iostream>
#include <limits>
#include "Library.h"

using namespace std;

void showMenu() {
    cout << "\n========== Library Management System ==========" << endl;
    cout << "1. View all books" << endl;
    cout << "2. View all patrons" << endl;
    cout << "3. Add new patron" << endl;
    cout << "4. Check out book" << endl;
    cout << "5. Return book" << endl;
    cout << "6. Search book by author" << endl;
    cout << "7. Search book by genre" << endl;
    cout << "8. Exit" << endl;
    cout << "Enter your choice: ";
}

Genre chooseGenre() {
    int choice;

    cout << "\nChoose Genre:" << endl;
    cout << "1. Fiction" << endl;
    cout << "2. NonFiction" << endl;
    cout << "3. Mystery" << endl;
    cout << "4. Science" << endl;
    cout << "5. Biography" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    switch (choice) {
        case 1: return Genre::Fiction;
        case 2: return Genre::NonFiction;
        case 3: return Genre::Mystery;
        case 4: return Genre::Science;
        case 5: return Genre::Biography;
        default:
            throw invalid_argument("Invalid genre choice.");
    }
}

int main() {
    Library library;

    try {
        library.loadData();
    } catch (const exception& e) {
        cout << "Application Error: " << e.what() << endl;
        return 1;
    }

    int choice = 0;

    while (choice != 8) {
        try {
            showMenu();
            cin >> choice;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 1) {
                library.displayBooks();
            } 
            else if (choice == 2) {
                library.displayPatrons();
            } 
            else if (choice == 3) {
                string name;
                int id;

                cout << "Enter patron ID: ";
                cin >> id;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter patron name: ";
                getline(cin, name);

                library.addPatron(Patron(name, id));
                cout << "Patron added successfully." << endl;
            } 
            else if (choice == 4) {
                int patronId;
                string title;

                cout << "Enter patron ID: ";
                cin >> patronId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter book title: ";
                getline(cin, title);

                library.checkoutBook(patronId, title);
            } 
            else if (choice == 5) {
                int patronId;
                string title;

                cout << "Enter patron ID: ";
                cin >> patronId;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter book title: ";
                getline(cin, title);

                library.returnBook(patronId, title);
            } 
            else if (choice == 6) {
                string author;

                cout << "Enter author name: ";
                getline(cin, author);

                library.searchByAuthor(author);
            } 
            else if (choice == 7) {
                Genre genre = chooseGenre();
                library.searchByGenre(genre);
            } 
            else if (choice == 8) {
                library.saveData();
                cout << "Data saved. Exiting program." << endl;
            } 
            else {
                cout << "Invalid menu choice. Try again." << endl;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}