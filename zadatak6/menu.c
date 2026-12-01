#include "receipts.h"

int HandleQuery(ReceiptPosition head)
{
    char name[MAX_NAME] = "";
    char from[DATE_SIZE] = "";
    char to[DATE_SIZE] = "";
    double totalMoney = 0.0;
    int totalQuantity = 0;
    int receiptCount = 0;

    if (ReadLine("Article name: ", name, MAX_NAME) != SUCCESS)
        return INPUT_ERROR;
    if (ReadDate("From (YYYY-MM-DD): ", from) != SUCCESS)
        return INPUT_ERROR;
    if (ReadDate("To   (YYYY-MM-DD): ", to) != SUCCESS)
        return INPUT_ERROR;

    if (strcmp(from, to) > 0) {
        printf("'From' date is after 'To' date.\n");
        return INPUT_ERROR;
    }

    QueryArticle(head, name, from, to, &totalMoney, &totalQuantity, &receiptCount);

    if (totalQuantity == 0)
        printf("'%s' was not bought between %s and %s.\n", name, from, to);
    else
        printf("'%s' from %s to %s: quantity %d, spent %.2f EUR (on %d receipts)\n",
               name, from, to, totalQuantity, totalMoney, receiptCount);

    return SUCCESS;
}

int HandleMostExpensive(ReceiptPosition head)
{
    char date[DATE_SIZE] = "";
    char fileName[MAX_FILE_NAME] = "";
    double total = 0.0;

    if (head->next == NULL) {
        printf("No receipts.\n");
        return SUCCESS;
    }

    FindMostExpensiveReceipt(head, date, fileName, &total);
    printf("Most expensive receipt: %s (%s), %.2f EUR\n", date, fileName, total);

    return SUCCESS;
}

int HandlePriceHistory(ReceiptPosition head)
{
    char name[MAX_NAME] = "";

    if (ReadLine("Article name: ", name, MAX_NAME) != SUCCESS)
        return INPUT_ERROR;

    PrintPriceHistory(head, name);
    return SUCCESS;
}

int HandleCompare(ReceiptPosition head)
{
    char firstName[MAX_FILE_NAME] = "";
    char secondName[MAX_FILE_NAME] = "";
    ReceiptPosition first = NULL;
    ReceiptPosition second = NULL;

    if (ReadLine("First receipt file: ", firstName, MAX_FILE_NAME) != SUCCESS)
        return INPUT_ERROR;
    if (ReadLine("Second receipt file: ", secondName, MAX_FILE_NAME) != SUCCESS)
        return INPUT_ERROR;

    first = FindReceiptByFileName(head, firstName);
    second = FindReceiptByFileName(head, secondName);

    if (first == NULL || second == NULL) {
        printf("Receipt not found.\n");
        return SUCCESS;
    }

    CompareReceipts(first, second);
    return SUCCESS;
}

int PrintMenu(void)
{
    printf("\n----------- MENU -----------\n");
    printf("%d - print all receipts\n", MENU_PRINT_ALL);
    printf("%d - query article in period\n", MENU_QUERY);
    printf("%d - most expensive receipt\n", MENU_MOST_EXPENSIVE);
    printf("%d - monthly report\n", MENU_MONTHLY);
    printf("%d - price history of article\n", MENU_PRICE_HISTORY);
    printf("%d - inflation report\n", MENU_INFLATION);
    printf("%d - compare two receipts\n", MENU_COMPARE);
    printf("%d - exit\n", MENU_EXIT);

    return SUCCESS;
}

int ReadMenuChoice(int* choice)
{
    char input[MAX_LINE] = "";

    if (ReadLine("Choice: ", input, MAX_LINE) != SUCCESS)
        return INPUT_ERROR;

    if (sscanf(input, "%d", choice) != 1) {
        printf("Please enter a number.\n");
        *choice = -1;
    }

    return SUCCESS;
}
