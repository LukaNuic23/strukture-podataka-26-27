#include "receipts.h"

ArticlePosition CreateArticle(const char* name, int quantity, double price)
{
    ArticlePosition newArticle = NULL;

    newArticle = (ArticlePosition)malloc(sizeof(Article));
    if (newArticle == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(newArticle->name, name);
    newArticle->quantity = quantity;
    newArticle->price = price;
    newArticle->next = NULL;

    return newArticle;
}

ReceiptPosition CreateReceipt(const char* date, const char* fileName)
{
    ReceiptPosition newReceipt = NULL;

    newReceipt = (ReceiptPosition)malloc(sizeof(Receipt));
    if (newReceipt == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(newReceipt->date, date);
    strcpy(newReceipt->fileName, fileName);

    newReceipt->articlesHead.name[0] = '\0';
    newReceipt->articlesHead.quantity = 0;
    newReceipt->articlesHead.price = 0.0;
    newReceipt->articlesHead.next = NULL;

    newReceipt->next = NULL;

    return newReceipt;
}

PriceChangePosition CreatePriceChange(const char* name, double price)
{
    PriceChangePosition newChange = NULL;

    newChange = (PriceChangePosition)malloc(sizeof(PriceChange));
    if (newChange == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(newChange->name, name);
    newChange->firstPrice = price;
    newChange->lastPrice = price;
    newChange->percentChange = 0.0;
    newChange->timesBought = 1;
    newChange->next = NULL;

    return newChange;
}
