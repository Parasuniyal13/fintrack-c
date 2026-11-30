
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "transaction.h"

#define FILE_NAME "data/transactions.txt"
#define MAX_TRANSACTIONS 1000
#define MAX_CATEGORIES 100

/* Transaction Structure */

typedef struct
{
    int id;
    char type[10];
    double amount;
    char month[8];
    char category[30];
    char description[100];

} Transaction;

/* Global Transaction Storage */

Transaction records[MAX_TRANSACTIONS];
int recordCount = 0;


/* Check Valid Month */

int isValidMonth(const char *month)
{
    if (strlen(month) != 7)
        return 0;

    if (month[4] != '-')
        return 0;

    for (int i = 0; i < 7; i++)
    {
        if (i != 4 && !isdigit((unsigned char)month[i]))
            return 0;
    }

    int year = atoi(month);
    int mon = atoi(month + 5);

    if (year < 1 || mon < 1 || mon > 12)
        return 0;

    return 1;
}


/* Read Text Input */

int readText(const char *message, char *buffer, int size)
{
    printf("%s", message);

    if (fgets(buffer, size, stdin) == NULL)
        return 0;

    if (strchr(buffer, '\n') == NULL)
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF);

        printf("Input is too long!\n");
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strlen(buffer) == 0)
    {
        printf("Input cannot be empty!\n");
        return 0;
    }

    if (strchr(buffer, '|') != NULL)
    {
        printf("Please do not use | character!\n");
        return 0;
    }

    return 1;
}


/* Read Amount */

int readAmount(double *amount)
{
    char input[50];
    char *end;

    if (!readText("Enter amount: ", input, sizeof(input)))
        return 0;

    *amount = strtod(input, &end);

    if (end == input || *end != '\0' ||
        *amount <= 0 || *amount > 1000000000000.0)
    {
        printf("Invalid amount!\n");
        return 0;
    }

    return 1;
}


/* Read Month */

int readMonth(char *month)
{
    char input[16];

    if (!readText("Enter month (YYYY-MM): ",
                  input, sizeof(input)))
        return 0;

    if (!isValidMonth(input))
    {
        printf("Invalid month! Use YYYY-MM format.\n");
        return 0;
    }

    strcpy(month, input);
    return 1;
}


/* Load Transactions From File */

void loadTransactions(void)
{
    FILE *fp;
    char line[250];
    int maxID = 0;

    recordCount = 0;

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    while (fgets(line, sizeof(line), fp) != NULL &&
           recordCount < MAX_TRANSACTIONS)
    {
        Transaction t = {0};

        /* New Format:
           ID|TYPE|AMOUNT|MONTH|CATEGORY|DESCRIPTION */

        if (sscanf(line,
            "%d|%9[^|]|%lf|%7[^|]|%29[^|]|%99[^\n]",
            &t.id, t.type, &t.amount,
            t.month, t.category, t.description) == 6)
        {
            if (t.id > maxID)
                maxID = t.id;
        }

        /* Previous Format:
           ID|TYPE|AMOUNT|CATEGORY|DESCRIPTION */

        else if (sscanf(line,
            "%d|%9[^|]|%lf|%29[^|]|%99[^\n]",
            &t.id, t.type, &t.amount,
            t.category, t.description) == 5)
        {
            strcpy(t.month, "0000-00");

            if (t.id > maxID)
                maxID = t.id;
        }

        /* Old Format:
           TYPE|AMOUNT|CATEGORY|DESCRIPTION */

        else if (sscanf(line,
            "%9[^|]|%lf|%29[^|]|%99[^\n]",
            t.type, &t.amount,
            t.category, t.description) == 4)
        {
            t.id = 0;
            strcpy(t.month, "0000-00");
        }

        else
        {
            continue;
        }

        if (t.amount <= 0 ||
            (strcmp(t.type, "INCOME") != 0 &&
             strcmp(t.type, "EXPENSE") != 0))
        {
            continue;
        }

        records[recordCount++] = t;
    }

    fclose(fp);

    /* Assign IDs To Old Transactions */

    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].id == 0)
        {
            records[i].id = ++maxID;
        }
    }
}


/* Save Transactions To File */

void saveTransactions(void)
{
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL)
    {
        printf("Unable to save transactions!\n");
        return;
    }

    for (int i = 0; i < recordCount; i++)
    {
        fprintf(fp, "%d|%s|%.2f|%s|%s|%s\n",
                records[i].id,
                records[i].type,
                records[i].amount,
                records[i].month,
                records[i].category,
                records[i].description);
    }

    fclose(fp);
}


/* Add Income Or Expense */

void addTransaction(const char *type)
{
    double amount;
    char month[8];
    char category[30];
    char description[100];

    loadTransactions();

    if (recordCount >= MAX_TRANSACTIONS)
    {
        printf("Transaction limit reached!\n");
        return;
    }

    printf("\n========== ADD %s ==========\n", type);

    if (!readAmount(&amount))
        return;

    if (!readMonth(month))
        return;

    if (!readText("Enter category: ",
                  category, sizeof(category)))
        return;

    if (!readText("Enter description: ",
                  description, sizeof(description)))
        return;

    int newID = 0;

    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].id > newID)
            newID = records[i].id;
    }

    records[recordCount].id = newID + 1;

    strcpy(records[recordCount].type, type);
    records[recordCount].amount = amount;
    strcpy(records[recordCount].month, month);
    strcpy(records[recordCount].category, category);
    strcpy(records[recordCount].description, description);

    recordCount++;

    saveTransactions();

    printf("\nTransaction added successfully!\n");
    printf("Transaction ID: %d\n", newID + 1);
}


/* View Transactions */

void viewTransactions(void)
{
    loadTransactions();

    if (recordCount == 0)
    {
        printf("\nNo transactions found!\n");
        return;
    }

    printf("\n========== TRANSACTION HISTORY ==========\n");

    printf("%-5s %-10s %-12s %-10s %-15s %s\n",
           "ID", "TYPE", "AMOUNT", "MONTH",
           "CATEGORY", "DESCRIPTION");

    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < recordCount; i++)
    {
        printf("%-5d %-10s Rs.%-8.2f %-10s %-15s %s\n",
               records[i].id,
               records[i].type,
               records[i].amount,
               records[i].month,
               records[i].category,
               records[i].description);
    }

    printf("--------------------------------------------------------------------------\n");
}


/* Financial Dashboard */

void showDashboard(void)
{
    double totalIncome = 0;
    double totalExpense = 0;

    loadTransactions();

    for (int i = 0; i < recordCount; i++)
    {
        if (strcmp(records[i].type, "INCOME") == 0)
            totalIncome += records[i].amount;

        else if (strcmp(records[i].type, "EXPENSE") == 0)
            totalExpense += records[i].amount;
    }

    printf("\n====================================\n");
    printf("         FINTRACK DASHBOARD\n");
    printf("====================================\n");

    printf("Total Income       : Rs. %.2f\n", totalIncome);
    printf("Total Expenses     : Rs. %.2f\n", totalExpense);

    printf("------------------------------------\n");

    printf("Available Balance  : Rs. %.2f\n",
           totalIncome - totalExpense);

    printf("Total Transactions : %d\n", recordCount);

    printf("====================================\n");
}


/* Edit Transaction */

void editTransaction(void)
{
    int id, found = 0;
    double amount;

    char month[8];
    char category[30];
    char description[100];

    loadTransactions();

    printf("\nEnter Transaction ID to edit: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        return;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].id == id)
        {
            found = 1;

            printf("\nCurrent Transaction:\n");
            printf("Type        : %s\n", records[i].type);
            printf("Amount      : %.2f\n", records[i].amount);
            printf("Month       : %s\n", records[i].month);
            printf("Category    : %s\n", records[i].category);
            printf("Description : %s\n", records[i].description);

            printf("\nEnter New Details:\n");

            if (!readAmount(&amount))
                return;

            if (!readMonth(month))
                return;

            if (!readText("Enter new category: ",
                          category, sizeof(category)))
                return;

            if (!readText("Enter new description: ",
                          description, sizeof(description)))
                return;

            records[i].amount = amount;

            strcpy(records[i].month, month);
            strcpy(records[i].category, category);
            strcpy(records[i].description, description);

            saveTransactions();

            printf("\nTransaction updated successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nTransaction ID not found!\n");
}


/* Delete Transaction */

void deleteTransaction(void)
{
    int id, found = 0;

    loadTransactions();

    printf("\nEnter Transaction ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        printf("Invalid ID!\n");

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);

        return;
    }

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    for (int i = 0; i < recordCount; i++)
    {
        if (records[i].id == id)
        {
            found = 1;

            printf("\nTransaction: %s | Rs. %.2f | %s\n",
                   records[i].type,
                   records[i].amount,
                   records[i].category);

            char confirm[10];

            printf("Are you sure? (yes/no): ");

            if (fgets(confirm, sizeof(confirm), stdin) == NULL)
                return;

            confirm[strcspn(confirm, "\n")] = '\0';

            if (strcmp(confirm, "yes") != 0 &&
                strcmp(confirm, "YES") != 0)
            {
                printf("\nDeletion cancelled.\n");
                return;
            }

            for (int j = i; j < recordCount - 1; j++)
            {
                records[j] = records[j + 1];
            }

            recordCount--;

            saveTransactions();

            printf("\nTransaction deleted successfully!\n");
            break;
        }
    }

    if (!found)
        printf("\nTransaction ID not found!\n");
}


/* Case-Insensitive Search */

int containsIgnoreCase(const char *text, const char *keyword)
{
    while (*text)
    {
        const char *a = text;
        const char *b = keyword;

        while (*a && *b &&
               tolower((unsigned char)*a) ==
               tolower((unsigned char)*b))
        {
            a++;
            b++;
        }

        if (*b == '\0')
            return 1;

        text++;
    }

    return 0;
}


/* Search Transactions */

void searchTransactions(void)
{
    char keyword[100];
    int found = 0;

    loadTransactions();

    if (recordCount == 0)
    {
        printf("\nNo transactions available!\n");
        return;
    }

    if (!readText("\nEnter search keyword: ",
                  keyword, sizeof(keyword)))
        return;

    printf("\n========== SEARCH RESULTS ==========\n");

    for (int i = 0; i < recordCount; i++)
    {
        if (containsIgnoreCase(records[i].type, keyword) ||
            containsIgnoreCase(records[i].category, keyword) ||
            containsIgnoreCase(records[i].description, keyword))
        {
            printf("\nID          : %d\n", records[i].id);
            printf("Type        : %s\n", records[i].type);
            printf("Amount      : Rs. %.2f\n", records[i].amount);
            printf("Month       : %s\n", records[i].month);
            printf("Category    : %s\n", records[i].category);
            printf("Description : %s\n", records[i].description);

            found = 1;
        }
    }

    if (!found)
        printf("\nNo matching transactions found!\n");

    printf("====================================\n");
}


/* Monthly Financial Report */

void monthlyReport(void)
{
    char month[8];

    double totalIncome = 0;
    double totalExpense = 0;

    char categories[MAX_CATEGORIES][30];
    double categoryTotals[MAX_CATEGORIES] = {0};

    int categoryCount = 0;

    loadTransactions();

    if (recordCount == 0)
    {
        printf("\nNo transactions available!\n");
        return;
    }

    if (!readMonth(month))
        return;

    for (int i = 0; i < recordCount; i++)
    {
        if (strcmp(records[i].month, month) == 0)
        {
            if (strcmp(records[i].type, "INCOME") == 0)
            {
                totalIncome += records[i].amount;
            }

            else if (strcmp(records[i].type, "EXPENSE") == 0)
            {
                totalExpense += records[i].amount;

                int found = 0;

                for (int j = 0; j < categoryCount; j++)
                {
                    if (strcmp(categories[j],
                               records[i].category) == 0)
                    {
                        categoryTotals[j] += records[i].amount;
                        found = 1;
                        break;
                    }
                }

                if (!found && categoryCount < MAX_CATEGORIES)
                {
                    strcpy(categories[categoryCount],
                           records[i].category);

                    categoryTotals[categoryCount] =
                        records[i].amount;

                    categoryCount++;
                }
            }
        }
    }

    printf("\n====================================\n");
    printf("       MONTHLY FINANCIAL REPORT\n");
    printf("====================================\n");

    printf("Month           : %s\n", month);
    printf("Total Income    : Rs. %.2f\n", totalIncome);
    printf("Total Expenses  : Rs. %.2f\n", totalExpense);

    printf("------------------------------------\n");

    printf("Monthly Savings : Rs. %.2f\n",
           totalIncome - totalExpense);

    printf("------------------------------------\n");
    printf("CATEGORY-WISE EXPENSES\n");

    if (categoryCount == 0)
    {
        printf("No expenses recorded.\n");
    }

    for (int i = 0; i < categoryCount; i++)
    {
        printf("%-20s Rs. %.2f\n",
               categories[i], categoryTotals[i]);
    }

    printf("====================================\n");
}
