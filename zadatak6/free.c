#include "receipts.h"

int FreeArticles(ArticlePosition head)
{
    ArticlePosition toDelete = NULL;

    while (head->next != NULL) {
        toDelete = head->next;
        head->next = toDelete->next;
        free(toDelete);
    }

    return SUCCESS;
}

int FreeReceipts(ReceiptPosition head)
{
    ReceiptPosition toDelete = NULL;

    while (head->next != NULL) {
        toDelete = head->next;
        head->next = toDelete->next;

        FreeArticles(&toDelete->articlesHead);
        free(toDelete);
    }

    return SUCCESS;
}

int FreePriceChanges(PriceChangePosition head)
{
    PriceChangePosition toDelete = NULL;

    while (head->next != NULL) {
        toDelete = head->next;
        head->next = toDelete->next;
        free(toDelete);
    }

    return SUCCESS;
}
