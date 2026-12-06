#include "BudgetTracker.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

BudgetTracker::BudgetTracker(){
  balance = 0.0;
  nextId = 1;
  root = nullptr;
}

BSTNode* BudgetTracker::insertExpense(BSTNode* node, Transaction t){
  if(node == nullptr){
    return new BSTNode(t);
  }

  // smaller expenses go left, larger go right
  if(t.amount < node->data.amount){
    node->left = insertExpense(node->left, t);
  }
  else{
    node->right = insertExpense(node->right, t);
  }

  return node;
}

void BudgetTracker::inOrderTraversal(BSTNode* node){
  if(node == nullptr){
    return;
  }

  inOrderTraversal(node->left);
  cout << "ID: " << node->data.id << " | " << node->data.category
       << " | $" << fixed << setprecision(2) << node->data.amount
       << " | " << node->data.description << endl;
  inOrderTraversal(node->right);
}

void BudgetTracker::displayExpensesSorted(){
  if(root == nullptr){
    cout << "No expenses recorded yet." << endl;
    return;
  }

  cout << "\n  Expenses (Lowest to Highest)  " << endl;
  inOrderTraversal(root);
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
    root = insertExpense(root, t); // add expense to BST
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

  // keep queue ordered by due date (earliest first)
  vector<Transaction> temp;
  while(!upcomingBills.empty()){
    temp.push_back(upcomingBills.front());
    upcomingBills.pop();
  }

  for(int i = 0; i < temp.size(); i++){
    for(int j = i + 1; j < temp.size(); j++){
      if(temp[j].dueDate < temp[i].dueDate){
        Transaction swapTemp = temp[i];
        temp[i] = temp[j];
        temp[j] = swapTemp;
      }
    }
  }

  for(int i = 0; i < temp.size(); i++){
    upcomingBills.push(temp[i]);
  }

  cout << "Bill added to queue (ID: " << bill.id << ") - Due: " << dueDate << endl;
}

void BudgetTracker::viewPendingBills(){
  if(upcomingBills.empty()){
    cout << "No pending bills in queue." << endl;
    return;
  }

  queue<Transaction> temp = upcomingBills;
  cout << "\n  Pending Bills  " << endl;
  while(!temp.empty()){
    Transaction bill = temp.front();
    temp.pop();
    cout << "ID: " << bill.id << " | Due: " << bill.dueDate << " | " << bill.category
         << " | $" << fixed << setprecision(2) << bill.amount << " | " << bill.description << endl;
  }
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
  root = insertExpense(root, bill); // add paid bill to expense BST

  cout << "Paid bill: " << bill.description << " (Due: " << bill.dueDate << ") - $" 
       << fixed << setprecision(2) << bill.amount << endl;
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

