#include "receipts.h"

int CalculateReceiptTotal(ReceiptPosition receipt, double* total)
{
    ArticlePosition current = receipt->articlesHead.next;

    *total = 0.0;

    while (current != NULL) {
        *total += current->quantity * current->price;
        current = current->next;
    }

    return SUCCESS;
}

int PrintReceipt(ReceiptPosition receipt)
{
    ArticlePosition current = receipt->articlesHead.next;
    double total = 0.0;

    printf("\n=== %s (%s) ===\n", receipt->date, receipt->fileName);

    if (current == NULL)
        printf("  (no articles)\n");

    while (current != NULL) {
        printf("  %-20s %4d x %8.2f = %9.2f\n",
               current->name, current->quantity, current->price,
               current->quantity * current->price);
        current = current->next;
    }

    CalculateReceiptTotal(receipt, &total);
    printf("  %-20s %26.2f EUR\n", "TOTAL", total);

    return SUCCESS;
}

int PrintAllReceipts(ReceiptPosition head)
{
    ReceiptPosition current = head->next;

    if (current == NULL) {
        printf("No receipts.\n");
        return SUCCESS;
    }

    while (current != NULL) {
        PrintReceipt(current);
        current = current->next;
    }

    return SUCCESS;
}
