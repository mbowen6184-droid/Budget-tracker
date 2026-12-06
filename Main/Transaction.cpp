#include "Transaction.h"
#include <stdexcept>

void validateTransaction(const Transaction& transaction) {
    if (transaction.id <= 0) {
        throw std::invalid_argument("Transaction ID must be positive.");
    }

    if (transaction.amount <= 0) {
        throw std::invalid_argument("Amount must be greater than zero.");
    }

    if (transaction.category.empty()) {
        throw std::invalid_argument("Category cannot be empty.");
    }

    if (transaction.description.empty()) {
        throw std::invalid_argument("Description cannot be empty.");
    }
}