#include "BudgetTracker.h"
#include <iostream>
#include <string>
using namespace std;

void runEndToEndDemo(BudgetTracker& tracker) {
  cout << "\n=== Running End-to-End Sample Demo ===" << endl;
  tracker.addTransaction(101, "Income", "Job", 3000.00, "Monthly paycheck");
  tracker.addTransaction(102, "Expense", "Rent", 1200.00, "Apartment rent");
  tracker.addTransaction(103, "Expense", "Food", 250.00, "Weekly groceries");
  // Test duplicate ID handling
  tracker.addTransaction(101, "Expense", "Miscellaneous", 50.00, "Duplicate ID test");
  tracker.addSavingsGoal("Emergency Fund", 600.00);
  // Display history, search by ID, and show income distribution graph
  tracker.displayHistory();
  tracker.searchById(102);
  tracker.displayIncomeDistribution();
  cout << "End-to-End Demo Complete" << endl;
}

int main() {
  BudgetTracker tracker;
  int choice = 0;

  while (choice != 11) {
    cout << "\n=== Budget Tracker Menu ===" << endl;
    cout << "1. Add Income / Expense" << endl;
    cout << "2. Queue Upcoming Bill" << endl;
    cout << "3. View Pending Bills" << endl;
    cout << "4. Pay Next Bill" << endl;
    cout << "5. Display Transaction History" << endl;
    cout << "6. Display Expenses (lowest to highest)" << endl;
    cout << "7. Search Transaction by ID" << endl;
    cout << "8. Add to Savings Goal" << endl;
    cout << "9. View Income Distribution Graph" << endl;
    cout << "10. Run End-to-End Sample Demo" << endl;
    cout << "11. Exit" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
      int id;
      string type, category, desc;
      double amount;
      cout << "Transaction ID: ";
      cin >> id;
      cout << "Type (Income/Expense): ";
      cin >> type;
      cout << "Category: ";
      cin >> category;
      cout << "Amount: $";
      cin >> amount;
      cin.ignore();
      cout << "Description: ";
      getline(cin, desc);
      tracker.addTransaction(id, type, category, amount, desc);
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
      tracker.viewPendingBills();
    } 
    else if (choice == 4) {
      tracker.payNextBill();
    } 
    else if (choice == 5) {
      tracker.displayHistory();
    } 
    else if (choice == 6) {
      tracker.displayExpensesSorted();
    }
    else if (choice == 7) {
      int id;
      cout << "Enter Transaction ID: ";
      cin >> id;
      tracker.searchById(id);
    } 
    else if (choice == 8) {
      string goalName;
      double amount;
      cin.ignore();
      cout << "Savings Goal Name: ";
      getline(cin, goalName);
      cout << "Amount to Allocate: $";
      cin >> amount;
      tracker.addSavingsGoal(goalName, amount);
    }
    else if (choice == 9) {
      tracker.displayIncomeDistribution();
    }
    else if (choice == 10) {
      runEndToEndDemo(tracker);
    }
    else if (choice == 11) {
      cout << "Exiting Budget Tracker. Bye!" << endl;
    }
    else {
      cout << "Invalid choice. Please try again." << endl;
    }
  }

  return 0;
}
