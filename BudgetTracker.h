#ifndef BUDGETTRACKER_H
#define BUDGETTRACKER_H

#include "Transaction.h"
#include <list>
#include <unordered_map>
#include <queue>
#include <string>
using namespace std;

class BudgetTracker{
private: 
  //stores the transactions
  list<Transaction> history;
  //hash table to search by id
  unordered_map<int, Transaction> lookupTable;
  //queue for upcoming bills
  queue<Transaction> upcomingBills;
  double balance;
  int nextId;
public:
  BudgetTracker();
  void addTransaction(string type, string category, double amount, string desc);
  void addUpcomingBill(string category, double amount, string desc, string dueDate);
  void viewPendingBills();
  void payNextBill();
  void displayHistory();
  void searchById(int id);
};

#endif

