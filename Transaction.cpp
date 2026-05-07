#include "Transaction.h"
#include <ctime>

Transaction::Transaction(int pid, string bt, string transactionType) {
    patronId = pid;
    bookTitle = bt;
    type = transactionType;

    time_t now = time(0);
    date = ctime(&now);

    if (!date.empty() && date.back() == '\n') {
        date.pop_back();
    }
}

void Transaction::displayTransaction() const {
    cout << "Transaction Type: " << type
         << " | Patron ID: " << patronId
         << " | Book: " << bookTitle
         << " | Date: " << date << endl;
}

string Transaction::toFileString() const {
    return type + "," + to_string(patronId) + "," + bookTitle + "," + date;
}