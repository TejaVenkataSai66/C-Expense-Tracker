#ifndef EXPENSE_H
#define EXPENSE_H


typedef struct {
    int day;
    int month;
    int year;
} Date;


typedef struct {
    Date date;
    char category[50];
    double amount;
} Expense;

// --- Function Declarations ---

// Adds a new expense to the records
void addExpense(Expense expenses[], int *expenseCount);

// Displays all recorded expenses
void viewExpenses(const Expense expenses[], int expenseCount);

// Generates and displays a summary for a specific month
void monthlySummary(const Expense expenses[], int expenseCount);

// Saves all expenses to a binary file
void saveExpensesToFile(const Expense expenses[], int expenseCount);

// Loads expenses from the binary file
void loadExpensesFromFile(Expense expenses[], int *expenseCount);

// Exports all expenses to a user-friendly CSV file
void exportToCSV(const Expense expenses[], int expenseCount);

#endif // EXPENSE_H