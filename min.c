
#include <stdio.h>
#include "transaction.h"

void displayMenu(void)
{
    printf("\n");
    printf("====================================\n");
    printf("             FINTRACK C\n");
    printf("      Personal Finance Manager\n");
    printf("====================================\n");

    printf("1. Add Income\n");
    printf("2. Add Expense\n");
    printf("3. View Transactions\n");
    printf("4. View Dashboard\n");
    printf("5. Monthly Reports\n");
    printf("6. Search Transactions\n");
    printf("7. Edit Transaction\n");
    printf("8. Delete Transaction\n");
    printf("0. Exit\n");

    printf("====================================\n");
}

int main(void)
{
    int choice;
    int ch;

    do
    {
        displayMenu();

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        while ((ch = getchar()) != '\n' && ch != EOF);

        switch (choice)
        {
            case 1:
                addTransaction("INCOME");
                break;

            case 2:
                addTransaction("EXPENSE");
                break;

            case 3:
                viewTransactions();
                break;

            case 4:
                showDashboard();
                break;

            case 5:
    monthlyReport();
    break;
              case 6:
                   searchTransactions();
                 break;

            case 7:
                editTransaction();
                break;

            case 8:
                deleteTransaction();
                break;

            case 0:
                printf("\nThank you for using FinTrack C!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 0);

    return 0;
}
