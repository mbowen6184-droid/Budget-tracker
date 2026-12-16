#include "BudgetTracker.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <stdexcept>
using namespace std;

BudgetTracker::BudgetTracker() {
  balance = 0.0;
  totalIncome = 0.0;
  nextId = 1;
  root = nullptr;
}

BSTNode* BudgetTracker::insertExpense(BSTNode* node, Transaction t) {
  if (node == nullptr) {
    return new BSTNode(t);
  }

  // smaller expenses go left, larger go right
  if (t.amount < node->data.amount) {
    node->left = insertExpense(node->left, t);
  } else {
    node->right = insertExpense(node->right, t);
  }

  return node;
}

void BudgetTracker::inOrderTraversal(BSTNode* node) {
  if (node == nullptr) {
    return;
  }

  inOrderTraversal(node->left);
  cout << "ID: " << node->data.id << " | " << node->data.category
       << " | $" << fixed << setprecision(2) << node->data.amount
       << " | " << node->data.description << endl;
  inOrderTraversal(node->right);
}

void BudgetTracker::displayExpensesSorted() {
  if (root == nullptr) {
    cout << "No expenses recorded yet." << endl;
    return;
  }

  cout << "\n  Expenses (Lowest to Highest)  " << endl;
  inOrderTraversal(root);
}

void BudgetTracker::addGraphEdge(const string& fromNode, const string& toNode, double amount) {
  // Check if edge already exists; if so, add to its weight
  for (auto& edge : distributionGraph[fromNode]) {
    if (edge.first == toNode) {
      edge.second += amount;
      return;
    }
  }
  // Otherwise, create a new directed weighted edge
  distributionGraph[fromNode].push_back({toNode, amount});
}

bool BudgetTracker::addTransaction(const Transaction& t) {
  // 1. Validate transaction fields
  try {
    validateTransaction(t);
  } catch (const invalid_argument& e) {
    cout << "Error: " << e.what() << endl;
    return false;
  }

  // 2. Check hash table for duplicate ID
  if (lookupTable.find(t.id) != lookupTable.end()) {
    cout << "Error: Duplicate Transaction ID (" << t.id << "). Transaction not added." << endl;
    return false;
  }

  // 3. Add to list and hash table
  history.push_back(t);
  lookupTable[t.id] = t;

  if (t.id >= nextId) {
    nextId = t.id + 1;
  }

  if (t.type == TransactionType::Income) {
    balance += t.amount;
    totalIncome += t.amount;
  } else {
    balance -= t.amount;
    root = insertExpense(root, t); // add expense to BST
    addGraphEdge("Income", "[Category] " + t.category, t.amount); // connect Income -> Spending Category
  }

  cout << "Transaction added! ID: " << t.id << endl;
  cout << "Remaining balance: $" << fixed << setprecision(2) << balance << endl;
  return true;
}

bool BudgetTracker::addTransaction(int id, string typeStr, string category, double amount, string desc) {
  TransactionType parsedType;
  if (typeStr == "Income" || typeStr == "income") {
    parsedType = TransactionType::Income;
  } else if (typeStr == "Expense" || typeStr == "expense") {
    parsedType = TransactionType::Expense;
  } else {
    cout << "Error: Type must be 'Income' or 'Expense'." << endl;
    return false;
  }

  Transaction t{id, parsedType, category, amount, desc, "n/a"};
  return addTransaction(t);
}

bool BudgetTracker::addSavingsGoal(string goalName, double amount) {
  if (goalName.empty()) {
    cout << "Error: Savings goal name cannot be empty." << endl;
    return false;
  }
  if (amount <= 0) {
    cout << "Error: Savings allocation must be greater than zero." << endl;
    return false;
  }
  if (amount > balance) {
    cout << "Error: Insufficient remaining balance ($" << fixed << setprecision(2)
         << balance << ") for this savings goal." << endl;
    return false;
  }

  balance -= amount;
  savingsGoals[goalName] += amount;
  addGraphEdge("Income", "[Savings] " + goalName, amount); // connect Income -> Savings Goal

  cout << "Allocated $" << fixed << setprecision(2) << amount
       << " to savings goal: " << goalName << endl;
  cout << "Remaining balance: $" << fixed << setprecision(2) << balance << endl;
  return true;
}

void BudgetTracker::displayIncomeDistribution() {
  cout << "\n=== Income Distribution Graph ===" << endl;
  cout << "Total Income: $" << fixed << setprecision(2) << totalIncome << endl;

  if (totalIncome <= 0) {
    cout << "No income recorded yet. Add income first to view distribution." << endl;
    return;
  }

  const auto& edges = distributionGraph["Income"];
  if (edges.empty()) {
    cout << "Income -> (No spending categories or savings goals allocated yet)" << endl;
    cout << "Unallocated Balance: $" << fixed << setprecision(2) << balance << " (100.0%)" << endl;
    return;
  }

  double totalAllocated = 0.0;
  cout << "\nGraph Connections (Adjacency List from 'Income'):" << endl;
  for (const auto& edge : edges) {
    string targetNode = edge.first;
    double amount = edge.second;
    totalAllocated += amount;

    double percent = (amount / totalIncome) * 100.0;
    int barLength = static_cast<int>(percent / 5.0); // 1 '#' per 5%

    cout << "  Income ---> " << left << setw(24) << targetNode
         << " | $" << right << setw(8) << fixed << setprecision(2) << amount
         << " (" << setw(5) << setprecision(1) << percent << "%) ";

    for (int i = 0; i < barLength; i++) {
      cout << "#";
    }
    cout << endl;
  }

  double unallocated = totalIncome - totalAllocated;
  if (unallocated > 0) {
    double unallocatedPercent = (unallocated / totalIncome) * 100.0;
    cout << "  Income ---> " << left << setw(24) << "[Unallocated Cash]"
         << " | $" << right << setw(8) << fixed << setprecision(2) << unallocated
         << " (" << setw(5) << setprecision(1) << unallocatedPercent << "%)" << endl;
  }
}

void BudgetTracker::addUpcomingBill(string category, double amount, string desc, string dueDate) {
  while (lookupTable.find(nextId) != lookupTable.end()) {
    nextId++;
  }

  Transaction bill{nextId++, TransactionType::Expense, category, amount, desc, dueDate};
  upcomingBills.push(bill);

  // keep queue ordered by due date (earliest first)
  vector<Transaction> temp;
  while (!upcomingBills.empty()) {
    temp.push_back(upcomingBills.front());
    upcomingBills.pop();
  }

  for (size_t i = 0; i < temp.size(); i++) {
    for (size_t j = i + 1; j < temp.size(); j++) {
      if (temp[j].dueDate < temp[i].dueDate) {
        Transaction swapTemp = temp[i];
        temp[i] = temp[j];
        temp[j] = swapTemp;
      }
    }
  }

  for (size_t i = 0; i < temp.size(); i++) {
    upcomingBills.push(temp[i]);
  }

  cout << "Bill added to queue (ID: " << bill.id << ") - Due: " << dueDate << endl;
}

void BudgetTracker::viewPendingBills() {
  if (upcomingBills.empty()) {
    cout << "No pending bills in queue." << endl;
    return;
  }

  queue<Transaction> temp = upcomingBills;
  cout << "\n  Pending Bills  " << endl;
  while (!temp.empty()) {
    Transaction bill = temp.front();
    temp.pop();
    cout << "ID: " << bill.id << " | Due: " << bill.dueDate << " | " << bill.category
         << " | $" << fixed << setprecision(2) << bill.amount << " | " << bill.description << endl;
  }
}

void BudgetTracker::payNextBill() {
  if (upcomingBills.empty()) {
    cout << "No upcoming bills to pay." << endl;
    return;
  }

  Transaction bill = upcomingBills.front();
  upcomingBills.pop();

  while (lookupTable.find(bill.id) != lookupTable.end()) {
    bill.id = nextId++;
  }

  history.push_back(bill);
  lookupTable[bill.id] = bill;
  balance -= bill.amount;
  root = insertExpense(root, bill); // add paid bill to expense BST
  addGraphEdge("Income", "[Category] " + bill.category, bill.amount); // connect Income -> Spending Category

  cout << "Paid bill: " << bill.description << " (Due: " << bill.dueDate << ") - $" 
       << fixed << setprecision(2) << bill.amount << endl;
  cout << "New balance: $" << balance << endl;
}

void BudgetTracker::displayHistory() {
  if (history.empty()) {
    cout << "No transactions yet" << endl;
    return;
  }
  cout << "\n  Transaction History  " << endl;
  for (const auto& t : history) {
    string typeLabel = (t.type == TransactionType::Income) ? "Income" : "Expense";
    cout << "ID: " << t.id << " | " << typeLabel << " | " << t.category
         << " | $" << fixed << setprecision(2) << t.amount << " | " << t.description << endl;
  }
  cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
}

const Transaction* BudgetTracker::searchById(int id) {
  auto it = lookupTable.find(id);
  if (it != lookupTable.end()) {
    const Transaction& t = it->second;
    string typeLabel = (t.type == TransactionType::Income) ? "Income" : "Expense";
    cout << "Found Transaction -> ID: " << t.id << " | " << typeLabel
         << " (" << t.category << "): $" << fixed << setprecision(2) << t.amount
         << " - " << t.description << endl;
    return &it->second;
  } else {
    cout << "Could not find transaction with ID " << id << endl;
    return nullptr;
  }
}

