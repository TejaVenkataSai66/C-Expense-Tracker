#include <stdio.h>
#include <stdlib.h> // For system("cls") or system("clear")
#include "expense.h"

#define MAX_EXPENSES 100

void printMenu() {
    printf("\n--- Personal Expense Tracker ---\n");
    printf("1. Add a new expense\n");
    printf("2. View all expenses\n");
    printf("3. View monthly summary\n");
    printf("4. Export expenses to CSV\n");
    printf("5. Exit\n");
    printf("---------------------------------\n");
    printf("Enter your choice: ");
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int expenseCount = 0;

    // Load existing data from file at the start
    loadExpensesFromFile(expenses, &expenseCount);

    int choice;
    while (1) {
        printMenu();
        scanf("%d", &choice);
        
        // You can add system("cls") for Windows or system("clear") for Linux/macOS here for a cleaner UI
        
        switch (choice) {
            case 1:
                addExpense(expenses, &expenseCount);
                break;
            case 2:
                viewExpenses(expenses, expenseCount);
                break;
            case 3:
                monthlySummary(expenses, expenseCount);
                break;
            case 4:
                exportToCSV(expenses, expenseCount);
                break;
            case 5:
                // Save data to file before exiting
                saveExpensesToFile(expenses, expenseCount);
                printf("\nGoodbye! Your expenses have been saved.\n");
                return 0; // Exit the program
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}