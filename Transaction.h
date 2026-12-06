#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
struct Transaction {
int id;
std::string type; // income and expenses
std::string catergory;
double amount;
std::string description;
std::string dueDate; //upcoming bills
}
