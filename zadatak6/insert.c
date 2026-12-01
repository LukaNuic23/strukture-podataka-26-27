#include "receipts.h"

int InsertArticleSorted(ArticlePosition head, ArticlePosition newArticle)
{
    ArticlePosition current = head;
    int cmp = 0;
    double difference = 0.0;

    while (current->next != NULL) {
        cmp = strcmp(current->next->name, newArticle->name);

        if (cmp > 0)
            break;

        if (cmp == 0) {
            difference = current->next->price - newArticle->price;
            if (difference < PRICE_EPSILON && difference > -PRICE_EPSILON) {
                current->next->quantity += newArticle->quantity;
                free(newArticle);
                return SUCCESS;
            }
        }

        current = current->next;
    }

    newArticle->next = current->next;
    current->next = newArticle;

    return SUCCESS;
}

int InsertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt)
{
    ReceiptPosition current = head;

    while (current->next != NULL && strcmp(current->next->date, newReceipt->date) <= 0)
        current = current->next;

    newReceipt->next = current->next;
    current->next = newReceipt;

    return SUCCESS;
}
