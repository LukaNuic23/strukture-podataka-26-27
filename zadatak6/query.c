#include "receipts.h"

int QueryArticle(ReceiptPosition head, const char* name, const char* from, const char* to,
                 double* totalMoney, int* totalQuantity, int* receiptCount)
{
    ReceiptPosition receipt = head->next;
    ArticlePosition article = NULL;
    int cmp = 0;
    int foundInReceipt = FALSE;

    *totalMoney = 0.0;
    *totalQuantity = 0;
    *receiptCount = 0;

    while (receipt != NULL) {
        if (strcmp(receipt->date, to) > 0)
            break;

        if (strcmp(receipt->date, from) >= 0) {
            foundInReceipt = FALSE;
            article = receipt->articlesHead.next;

            while (article != NULL) {
                cmp = strcmp(article->name, name);

                if (cmp > 0)
                    break;

                if (cmp == 0) {
                    *totalQuantity += article->quantity;
                    *totalMoney += article->quantity * article->price;
                    foundInReceipt = TRUE;
                }

                article = article->next;
            }

            if (foundInReceipt)
                (*receiptCount)++;
        }

        receipt = receipt->next;
    }

    return SUCCESS;
}
