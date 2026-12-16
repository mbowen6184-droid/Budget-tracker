#include "../Main/Transaction.h"
#include "../BudgetTracker.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

void runTransactionTests() {
    // Test a valid income transaction
    Transaction income{
        1,
        TransactionType::Income,
        "Job",
        2000.00,
        "Monthly paycheck"
    };

    validateTransaction(income);

    // Test a valid expense transaction
    Transaction expense{
        2,
        TransactionType::Expense,
        "Food",
        50.00,
        "Groceries"
    };

    validateTransaction(expense);

    // Test invalid amount
    try {
        Transaction invalidAmount{
            3,
            TransactionType::Expense,
            "Food",
            -10.00,
            "Invalid expense"
        };

        validateTransaction(invalidAmount);
        assert(false);
    }
    catch (const std::invalid_argument&) {
        std::cout << "Invalid amount test passed.\n";
    }

    // Test empty category
    try {
        Transaction invalidCategory{
            4,
            TransactionType::Expense,
            "",
            25.00,
            "Missing category"
        };

        validateTransaction(invalidCategory);
        assert(false);
    }
    catch (const std::invalid_argument&) {
        std::cout << "Empty category test passed.\n";
    }

    // Test BudgetTracker add, search, and duplicate ID handling
    BudgetTracker tracker;
    assert(tracker.addTransaction(income) == true);
    assert(tracker.addTransaction(expense) == true);

    // Duplicate ID should be rejected
    Transaction duplicateId{
        1,
        TransactionType::Expense,
        "Entertainment",
        30.00,
        "Duplicate ID test"
    };
    assert(tracker.addTransaction(duplicateId) == false);

    // Search by ID should find existing ID and return nullptr for missing ID
    const Transaction* found = tracker.searchById(2);
    assert(found != nullptr && found->category == "Food");
    assert(tracker.searchById(999) == nullptr);

    std::cout << "All transaction tests passed.\n";
}
