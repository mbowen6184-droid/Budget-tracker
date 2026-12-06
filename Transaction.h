#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <string>
using namespace std;
struct Transaction {
    int id;
    string type; // income and expenses
    string category;
    double amount;
    string description;
    string dueDate; // upcoming bills
};
#endif

