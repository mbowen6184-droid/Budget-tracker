#pragma once

#include <string>

enum class TransactionType {
    Income,
    Expense
};

struct Transaction {
    int id;
    TransactionType type;
    std::string category;
    double amount;
    std::string description;
};

void validateTransaction(const Transaction& transaction);
void runTransactionTests();