#include "receipts.h"

int main(void)
{
    Receipt head = { 0 };
    int choice = -1;
    int status = SUCCESS;

    status = ReadReceiptList(&head, RECEIPT_LIST_FILE);
    if (status != SUCCESS) {
        FreeReceipts(&head);
        return status;
    }

    while (choice != MENU_EXIT) {
        PrintMenu();

        if (ReadMenuChoice(&choice) != SUCCESS)
            break;

        switch (choice) {
        case MENU_PRINT_ALL:      PrintAllReceipts(&head);    break;
        case MENU_QUERY:          HandleQuery(&head);         break;
        case MENU_MOST_EXPENSIVE: HandleMostExpensive(&head); break;
        case MENU_MONTHLY:        PrintMonthlyReport(&head);  break;
        case MENU_PRICE_HISTORY:  HandlePriceHistory(&head);  break;
        case MENU_INFLATION:      PrintInflationReport(&head); break;
        case MENU_COMPARE:        HandleCompare(&head);       break;
        case MENU_EXIT:           printf("Bye!\n");           break;
        default:                  printf("Unknown option.\n"); break;
        }
    }

    FreeReceipts(&head);

    return SUCCESS;
}
