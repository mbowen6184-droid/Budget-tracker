#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;
struct Transaction {
int id;
string type; // income and expenses
string catergory;
double amount;
string description;
string dueDate; //upcoming bills
};
