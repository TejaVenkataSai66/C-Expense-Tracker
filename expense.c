#include <stdio.h>
#include <string.h>
#include "expense.h"

#define DATA_FILE "expenses.dat"
#define CSV_FILE "expenses.csv"

// Implementation to add an expense
void addExpense(Expense expenses[], int *expenseCount) {
    if (*expenseCount >= 100) { // Assuming a max of 100 expenses for this example
        printf("Expense tracker is full.\n");
        return;
    }

    Expense newExpense;

    printf("\nEnter Expense Details\n");
    printf("---------------------\n");
    printf("Date (DD MM YYYY): ");
    scanf("%d %d %d", &newExpense.date.day, &newExpense.date.month, &newExpense.date.year);

    printf("Category (e.g., Food, Travel): ");
    // Clear input buffer before reading string
    while (getchar() != '\n'); 
    fgets(newExpense.category, sizeof(newExpense.category), stdin);
    newExpense.category[strcspn(newExpense.category, "\n")] = 0; // Remove newline character

    printf("Amount: ");
    scanf("%lf", &newExpense.amount);

    expenses[*expenseCount] = newExpense;
    (*expenseCount)++;

    printf("\n✅ Expense added successfully!\n");
}

// Implementation to view all expenses
void viewExpenses(const Expense expenses[], int expenseCount) {
    if (expenseCount == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    printf("\n--- All Expenses ---\n");
    printf("--------------------------------------------------\n");
    printf("| %-12s | %-20s | %-10s |\n", "Date", "Category", "Amount");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < expenseCount; i++) {
        printf("| %02d-%02d-%-6d | %-20s | %-10.2f |\n",
               expenses[i].date.day, expenses[i].date.month, expenses[i].date.year,
               expenses[i].category, expenses[i].amount);
    }
    printf("--------------------------------------------------\n");
}

// Implementation for the monthly summary
void monthlySummary(const Expense expenses[], int expenseCount) {
    if (expenseCount == 0) {
        printf("\nNo expenses to summarize.\n");
        return;
    }

    int month, year;
    printf("\nEnter month and year for summary (MM YYYY): ");
    scanf("%d %d", &month, &year);

    double totalSpent = 0.0;
    // For simplicity, we'll track a few categories. A real app would use dynamic structures.
    char categories[10][50];
    double categoryTotals[10] = {0.0};
    int categoryCount = 0;

    for (int i = 0; i < expenseCount; i++) {
        if (expenses[i].date.month == month && expenses[i].date.year == year) {
            totalSpent += expenses[i].amount;

            // Check if we've seen this category before
            int found = 0;
            for (int j = 0; j < categoryCount; j++) {
                if (strcmp(categories[j], expenses[i].category) == 0) {
                    categoryTotals[j] += expenses[i].amount;
                    found = 1;
                    break;
                }
            }
            // If it's a new category, add it
            if (!found && categoryCount < 10) {
                strcpy(categories[categoryCount], expenses[i].category);
                categoryTotals[categoryCount] = expenses[i].amount;
                categoryCount++;
            }
        }
    }
    
    if (totalSpent == 0) {
        printf("\nNo expenses found for %02d-%d.\n", month, year);
        return;
    }

    // Find the highest spending category
    double maxSpent = 0.0;
    char highestCategory[50] = "N/A";
    for(int i = 0; i < categoryCount; i++) {
        if (categoryTotals[i] > maxSpent) {
            maxSpent = categoryTotals[i];
            strcpy(highestCategory, categories[i]);
        }
    }

    printf("\n--- Monthly Summary for %02d-%d ---\n", month, year);
    printf("Total Spent: %.2f\n", totalSpent);
    printf("Highest Spending Category: %s (%.2f)\n", highestCategory, maxSpent);
    printf("--------------------------------------\n");
}

// --- File Handling Functions ---

void saveExpensesToFile(const Expense expenses[], int expenseCount) {
    FILE *file = fopen(DATA_FILE, "wb"); // Write in binary mode
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }
    fwrite(expenses, sizeof(Expense), expenseCount, file);
    fclose(file);
}

void loadExpensesFromFile(Expense expenses[], int *expenseCount) {
    FILE *file = fopen(DATA_FILE, "rb"); // Read in binary mode
    if (file == NULL) {
        // File doesn't exist yet, which is fine on first run
        *expenseCount = 0;
        return;
    }
    // Read expenses one by one until the end of the file
    *expenseCount = fread(expenses, sizeof(Expense), 100, file);
    fclose(file);
}

void exportToCSV(const Expense expenses[], int expenseCount) {
    FILE *file = fopen(CSV_FILE, "w");
    if (file == NULL) {
        perror("Error creating CSV file");
        return;
    }

    // Write header
    fprintf(file, "Date,Category,Amount\n");

    // Write data rows
    for (int i = 0; i < expenseCount; i++) {
        fprintf(file, "%02d-%02d-%d,%s,%.2f\n",
                expenses[i].date.day, expenses[i].date.month, expenses[i].date.year,
                expenses[i].category, expenses[i].amount);
    }

    fclose(file);
    printf("\n✅ Data successfully exported to %s\n", CSV_FILE);
}