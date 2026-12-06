#include "BudgetTracker.h"
#include <iostream>
#include <string>
using namespace std;
int main() {
  BudgetTracker tracker;
  int choice = 0;
  while (choice != 6) {
    cout << "\n=== Budget Tracker Menu ===" << endl;
    cout << "1. Add Income / Expense" << endl;
    cout << "2. Queue Upcoming Bill" << endl;
    cout << "3. Pay Next Upcoming Bill" << endl;
    cout << "4. Display Transaction History" << endl;
    cout << "5. Search Transaction by ID" << endl;
    cout << "6. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    if (choice == 1) {
      string type, category, desc;
      double amount;
      cout << "Type (Income/Expense): ";
      cin >> type;
      cout << "Category: ";
      cin >> category;
      cout << "Amount: $";
      cin >> amount;
      cin.ignore();
      cout << "Description: ";
      getline(cin, desc);
      tracker.addTransaction(type, category, amount, desc);
    } 
    else if (choice == 2) {
      string category, desc, dueDate;
      double amount;
      cout << "Category: ";
      cin >> category;
      cout << "Amount: $";
      cin >> amount;
      cout << "Due Date (YYYY-MM-DD): ";
      cin >> dueDate;
      cin.ignore();
      cout << "Description: ";
      getline(cin, desc);
      tracker.addUpcomingBill(category, amount, desc, dueDate);
    } 
    else if (choice == 3) {
      tracker.payNextBill();
    } 
    else if (choice == 4) {
      tracker.displayHistory();
    } 
    else if (choice == 5) {
      int id;
      cout << "Enter Transaction ID: ";
      cin >> id;
      tracker.searchById(id);
    } 
    else if (choice == 6) {
      cout << "Exiting program. Goodbye!" << endl;
    } 
    else {
      cout << "Invalid option. Try again." << endl;
    }
  }

  return 0;
}

//Transaction Tests
#include <iostream>
#include "Transaction.h"

int main() {
    runTransactionTests();

    return 0;
}

