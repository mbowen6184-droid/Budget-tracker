**Build Instructions**
*Using Microsoft Visual Studio*

1. Clone the repository:
  git clone https://github.com/mbowen6184-droid/Budget-tracker.git

2. Open the project folder in Visual Studio.

3. Open the solution or project file.

4. Build the project by selecting Build → Build Solution, or press Ctrl + Shift + B.

5. Run the program by selecting Debug → Start Without Debugging, or press Ctrl + F5.

**Project Features**
- Add income and expense transactions.
- Assign transactions to categories.
- Display transaction history and search by transaction ID.
- Prevent duplicate transaction IDs and validate input.
- Queue upcoming bills, organize bills by due date, and pay the next pending bill.
- Display expenses from lowest to highest.
- Create savings goals and record contributions.
- Display savings progress, total income, total expenses, and remaining balance.
- Set spending limits by category, calculate category totals, display remaining budgets, and identify overspending.
- Display income distribution across spending categories and savings goals.

**Usage Instructions**

After starting the program, select an option from the menu:

1.Add Income / Expense
2. Queue Upcoming Bill
3. View Pending Bills
4. Pay Next Bill
5.Display Transaction History
6. Display Expenses from Lowest to Highest
7. Search Transaction by ID
8. Create Savings Goal
9. Add to Savings Goal
10. View Financial Summary
11. View Income Distribution Graph
12. Set Category Budget
13. View Category Budgets
14. Exit

**Data Structures Used**
1. List: 
   Stores transaction history in insertion order.

2. Hash table:
  Maps transaction IDs to transactions for fast lookup and duplicate detection.

4. Queue:
  Stores upcoming bills and processes pending bills in order.

4. Binary search tree:
  Stores expenses by amount and displays them from lowest to highest.

5. Graph:
  Represents income distribution across categories and savings goals.




