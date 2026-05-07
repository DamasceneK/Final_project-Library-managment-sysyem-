#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>
using namespace std;

class Transaction {
private:
    int patronId;
    string bookTitle;
    string date;
    string type;

public:
    Transaction(int pid, string bt, string transactionType);
    void displayTransaction() const;
    string toFileString() const;
};

#endif