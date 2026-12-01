#include "receipts.h"

int FindMostExpensiveReceipt(ReceiptPosition head, char* date, char* fileName, double* total)
{
    ReceiptPosition current = head->next;
    double receiptTotal = 0.0;
    int found = FALSE;

    *total = 0.0;

    while (current != NULL) {
        CalculateReceiptTotal(current, &receiptTotal);

        if (!found || receiptTotal > *total) {
            *total = receiptTotal;
            strcpy(date, current->date);
            strcpy(fileName, current->fileName);
            found = TRUE;
        }

        current = current->next;
    }

    return SUCCESS;
}

int PrintMonthlyReport(ReceiptPosition head)
{
    ReceiptPosition current = head->next;
    char currentMonth[MONTH_SIZE] = "";
    double monthTotal = 0.0;
    double receiptTotal = 0.0;
    int receiptsInMonth = 0;

    if (current == NULL) {
        printf("No receipts.\n");
        return SUCCESS;
    }

    printf("\nMonth     Receipts      Spent\n");

    while (current != NULL) {
        if (strncmp(current->date, currentMonth, MONTH_LENGTH) != 0) {
            if (receiptsInMonth > 0)
                printf("%-9s %8d %10.2f EUR\n", currentMonth, receiptsInMonth, monthTotal);

            strncpy(currentMonth, current->date, MONTH_LENGTH);
            currentMonth[MONTH_LENGTH] = '\0';
            monthTotal = 0.0;
            receiptsInMonth = 0;
        }

        CalculateReceiptTotal(current, &receiptTotal);
        monthTotal += receiptTotal;
        receiptsInMonth++;

        current = current->next;
    }

    printf("%-9s %8d %10.2f EUR\n", currentMonth, receiptsInMonth, monthTotal);

    return SUCCESS;
}

int PrintPriceHistory(ReceiptPosition head, const char* name)
{
    ReceiptPosition receipt = head->next;
    ArticlePosition article = NULL;
    double previousPrice = 0.0;
    int hasPrevious = FALSE;
    int cmp = 0;

    printf("\nPrice history for '%s':\n", name);

    while (receipt != NULL) {
        article = receipt->articlesHead.next;

        while (article != NULL) {
            cmp = strcmp(article->name, name);
            if (cmp > 0)
                break;

            if (cmp == 0) {
                printf("  %s  %8.2f", receipt->date, article->price);

                if (hasPrevious && article->price > previousPrice + PRICE_EPSILON)
                    printf("  (up %.2f)", article->price - previousPrice);
                else if (hasPrevious && article->price < previousPrice - PRICE_EPSILON)
                    printf("  (down %.2f)", previousPrice - article->price);

                printf("\n");
                previousPrice = article->price;
                hasPrevious = TRUE;
            }

            article = article->next;
        }

        receipt = receipt->next;
    }

    if (!hasPrevious)
        printf("  Article never bought.\n");

    return SUCCESS;
}

int UpdatePriceChange(PriceChangePosition head, const char* name, double price)
{
    PriceChangePosition current = head;
    PriceChangePosition newChange = NULL;
    int cmp = 0;

    while (current->next != NULL) {
        cmp = strcmp(current->next->name, name);

        if (cmp > 0)
            break;

        if (cmp == 0) {
            current->next->lastPrice = price;
            current->next->timesBought++;
            return SUCCESS;
        }

        current = current->next;
    }

    newChange = CreatePriceChange(name, price);
    if (newChange == NULL)
        return MALLOC_ERROR;

    newChange->next = current->next;
    current->next = newChange;

    return SUCCESS;
}

int SortByPercentChange(PriceChangePosition head)
{
    PriceChange sortedHead = { 0 };
    PriceChangePosition toMove = NULL;
    PriceChangePosition current = NULL;

    while (head->next != NULL) {
        toMove = head->next;
        head->next = toMove->next;

        current = &sortedHead;
        while (current->next != NULL && current->next->percentChange >= toMove->percentChange)
            current = current->next;

        toMove->next = current->next;
        current->next = toMove;
    }

    head->next = sortedHead.next;

    return SUCCESS;
}

int PrintInflationReport(ReceiptPosition head)
{
    PriceChange changesHead = { 0 };
    PriceChangePosition change = NULL;
    ReceiptPosition receipt = head->next;
    ArticlePosition article = NULL;
    int printed = 0;

    while (receipt != NULL) {
        article = receipt->articlesHead.next;

        while (article != NULL) {
            if (UpdatePriceChange(&changesHead, article->name, article->price) != SUCCESS) {
                FreePriceChanges(&changesHead);
                return MALLOC_ERROR;
            }
            article = article->next;
        }

        receipt = receipt->next;
    }

    change = changesHead.next;
    while (change != NULL) {
        if (change->firstPrice > PRICE_EPSILON)
            change->percentChange = (change->lastPrice - change->firstPrice) / change->firstPrice * PERCENT;
        change = change->next;
    }

    SortByPercentChange(&changesHead);

    printf("\n%-20s %10s %10s %10s\n", "Article", "First", "Last", "Change");

    change = changesHead.next;
    while (change != NULL) {
        if (change->timesBought >= MIN_TIMES_BOUGHT) {
            printf("%-20s %10.2f %10.2f %+9.1f %%\n",
                   change->name, change->firstPrice, change->lastPrice, change->percentChange);
            printed++;
        }
        change = change->next;
    }

    if (printed == 0)
        printf("No article was bought more than once.\n");

    FreePriceChanges(&changesHead);

    return SUCCESS;
}

ReceiptPosition FindReceiptByFileName(ReceiptPosition head, const char* fileName)
{
    ReceiptPosition current = head->next;

    while (current != NULL && strcmp(current->fileName, fileName) != 0)
        current = current->next;

    return current;
}

int CompareReceipts(ReceiptPosition first, ReceiptPosition second)
{
    ArticlePosition a = first->articlesHead.next;
    ArticlePosition b = second->articlesHead.next;
    double firstTotal = 0.0;
    double secondTotal = 0.0;
    int cmp = 0;
    int common = 0;

    printf("\n%-20s %10s %10s %10s\n", "Article", first->date, second->date, "Diff");

    while (a != NULL && b != NULL) {
        cmp = strcmp(a->name, b->name);

        if (cmp < 0) {
            a = a->next;
        }
        else if (cmp > 0) {
            b = b->next;
        }
        else {
            printf("%-20s %10.2f %10.2f %+10.2f\n", a->name, a->price, b->price, b->price - a->price);
            common++;
            a = a->next;
            b = b->next;
        }
    }

    if (common == 0)
        printf("No common articles.\n");

    CalculateReceiptTotal(first, &firstTotal);
    CalculateReceiptTotal(second, &secondTotal);
    printf("%-20s %10.2f %10.2f %+10.2f\n", "TOTAL", firstTotal, secondTotal, secondTotal - firstTotal);

    return SUCCESS;
}
