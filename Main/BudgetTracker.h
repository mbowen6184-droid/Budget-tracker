#ifndef BUDGETTRACKER_H
#define BUDGETTRACKER_H

#include "Transaction.h"
#include <list>
#include <unordered_map>
#include <queue>
#include <vector>
#include <utility>
#include <string>

using namespace std;

// Node for binary search tree
struct BSTNode {
    Transaction data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Transaction t) {
        data = t;
        left = nullptr;
        right = nullptr;
    }
};

struct SavingsGoal {
    string name;
    double targetAmount;
    double savedAmount;
};

class BudgetTracker {
private:
    // Savings goals
    list<SavingsGoal> savingsGoals;

    // Transaction list
    list<Transaction> history;

    // Hash table for searching by transaction ID
    unordered_map<int, Transaction> lookupTable;

    // Queue for upcoming bills
    queue<Transaction> upcomingBills;

    // Binary search tree for expenses
    BSTNode* root;

    double balance;
    double totalIncome;
    int nextId;

    // Graph adjacency list
    unordered_map<
        string,
        vector<pair<string, double>>
    > distributionGraph;

    unordered_map<string, double> categoryBudgets;

    // BST helper functions
    BSTNode* insertExpense(BSTNode* node, Transaction t);
    void inOrderTraversal(BSTNode* node);

    // Graph helper function
    void addGraphEdge(
        const string& fromNode,
        const string& toNode,
        double amount
    );

public:
    BudgetTracker();

    bool addTransaction(const Transaction& t);

    bool addTransaction(
        int id,
        string type,
        string category,
        double amount,
        string desc
    );

    void addUpcomingBill(
        string category,
        double amount,
        string desc,
        string dueDate
    );

    void viewPendingBills();
    void payNextBill();
    void displayHistory();

    const Transaction* searchById(int id);

    void displayExpensesSorted();

    // Savings goal functions
    void createSavingsGoal(
        const string& name,
        double targetAmount
    );

    void contributeToSavingsGoal(
        const string& name,
        double amount
    );

    void displaySavingsGoals();
    void displayFinancialSummary();

    void setCategoryBudget(
        const string& category,
        double budgetLimit
    );

    void displayCategoryBudgets();

    // Graph function
    void displayIncomeDistribution();
};

#endif 