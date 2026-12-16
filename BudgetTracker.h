#ifndef BUDGETTRACKER_H
#define BUDGETTRACKER_H

#include "Main/Transaction.h"
#include <list>
#include <unordered_map>
#include <queue>
#include <string>
using namespace std;

// node for binary search tree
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

class BudgetTracker{
private: 
  // stores the transactions
  list<Transaction> history;
  // hash table to search by id
  unordered_map<int, Transaction> lookupTable;
  // queue for upcoming bills
  queue<Transaction> upcomingBills;
  // root of the expense BST
  BSTNode* root;
  double balance;
  int nextId;

  // BST helper functions
  BSTNode* insertExpense(BSTNode* node, Transaction t);
  void inOrderTraversal(BSTNode* node);

public:
  BudgetTracker();
  bool addTransaction(const Transaction& t);
  bool addTransaction(int id, string type, string category, double amount, string desc);
  void addUpcomingBill(string category, double amount, string desc, string dueDate);
  void viewPendingBills();
  void payNextBill();
  void displayHistory();
  const Transaction* searchById(int id);
  void displayExpensesSorted();
};

#endif


