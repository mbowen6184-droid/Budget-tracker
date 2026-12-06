#include "BudgetTracker.h"
#include <iostream>
#include <iomanip>
using namespace std;
BudgetTracker::BudgetTracker(){
  balance = 0.0;
  nextId = 1;
}
void BudgetTracker::addTransaction(string type, string category, double amount, string desc){
  Transaction t;
  t.id = nextId++;
  t.type = type;
  t.category = category;
  t.amount = amount;
  t.description = desc;
  t.dueDate = "n/a";

  history.push_back(t);
  lookupTable[t.id] = t;

  if(type == "Income" || type == "income"){
    balance += amount;
  }
  else{
    balance -= amount;
  }

  cout << "Transaction added! ID: " << t.id << endl;
  cout << "Remaining balance: $" << fixed << setprecision(2) << balance << endl;
}

void BudgetTracker::addUpcomingBill(string category, double amount, string desc, string dueDate){
  Transaction bill;
  bill.id = nextId++;
  bill.type = "Expense";
  bill.category = category;
  bill.amount = amount;
  bill.description = desc;
  bill.dueDate = dueDate;

  upcomingBills.push(bill);
  cout << "Bill added to queue (ID: " << bill.id << ") - Due: " << dueDate << endl;
}

void BudgetTracker::payNextBill(){
  if(upcomingBills.empty()){
    cout << "No upcoming bills to pay." << endl;
    return;
  }

  Transaction bill = upcomingBills.front();
  upcomingBills.pop();
  history.push_back(bill);
  lookupTable[bill.id] = bill;
  balance -= bill.amount;
  cout << "Paid bill: " << bill.description << " ($" << fixed << setprecision(2) << bill.amount << ")" << endl;
  cout << "New balance: $" << balance << endl;
}

void BudgetTracker::displayHistory(){
  if(history.empty()){
    cout << "No transactions yet" << endl;
    return;
  }
  cout << "\n  Transaction History  " << endl;
  for(auto t: history){
    cout << "ID: " << t.id << " | " << t.type << " | " << t.category << " | $" << fixed << setprecision(2) << t.amount << " | " << t.description << endl;
  }
  cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
}
void BudgetTracker::searchById(int id){
  if(lookupTable.find(id) != lookupTable.end()) {
    Transaction t = lookupTable[id];
    cout << "Found Transaction -> ID: " << t.id << " | " << t.type << " (" << t.category << "): $" << fixed << setprecision(2) << t.amount << " - " << t.description << endl;
  }
  else{
    cout << "Could not find transaction with ID " << id << endl;
  }
}

