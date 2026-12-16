#include "BudgetTracker.h"
#include <iostream>
#include <string>
#include <limits>

using namespace std;

int main() {
    BudgetTracker tracker;
    int choice = 0;

    while (choice != 14) {
        cout << "\n=== Budget Tracker Menu ===" << endl;
        cout << "1. Add Income / Expense" << endl;
        cout << "2. Queue Upcoming Bill" << endl;
        cout << "3. View Pending Bills" << endl;
        cout << "4. Pay Next Bill" << endl;
        cout << "5. Display Transaction History" << endl;
        cout << "6. Display Expenses (lowest to highest)" << endl;
        cout << "7. Search Transaction by ID" << endl;
        cout << "8. Create Savings Goal" << endl;
        cout << "9. Add to Savings Goal" << endl;
        cout << "10. View Financial Summary" << endl;
        cout << "11. View Income Distribution Graph" << endl;
        cout << "12. Set Category Budget" << endl;
        cout << "13. View Category Budgets" << endl;
        cout << "14. Exit" << endl;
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

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Description: ";
            getline(cin, desc);

            tracker.addTransaction(
                id,
                type,
                category,
                amount,
                desc
            );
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

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Description: ";
            getline(cin, desc);

            tracker.addUpcomingBill(
                category,
                amount,
                desc,
                dueDate
            );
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
            double targetAmount;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Savings Goal Name: ";
            getline(cin, goalName);

            cout << "Target Amount: $";
            cin >> targetAmount;

            tracker.createSavingsGoal(
                goalName,
                targetAmount
            );
        }
        else if (choice == 9) {
            string goalName;
            double amount;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Savings Goal Name: ";
            getline(cin, goalName);

            cout << "Amount to Contribute: $";
            cin >> amount;

            tracker.contributeToSavingsGoal(
                goalName,
                amount
            );
        }
        else if (choice == 10) {
            tracker.displayFinancialSummary();
        }
        else if (choice == 11) {
            tracker.displayIncomeDistribution();
        }
        else if (choice == 12) {
            string category;
            double budgetLimit;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Category: ";
            getline(cin, category);

            cout << "Budget Limit: $";
            cin >> budgetLimit;

            tracker.setCategoryBudget(category, budgetLimit);
        }
        else if (choice == 13) {
            tracker.displayCategoryBudgets();
        }
        else if (choice == 14) {
            cout << "Exiting Budget Tracker. Bye!" << endl;
        }
        else {
            cout << "Invalid choice. Please try again." << endl;
        }
    }

    return 0;
}