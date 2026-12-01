#include "receipts.h"

int ParseArticleLine(char* line, char* name, int* quantity, double* price)
{
    char* lastSpace = NULL;
    char* comma = NULL;

    lastSpace = strrchr(line, ' ');
    if (lastSpace == NULL)
        return PARSE_ERROR;

    comma = strchr(lastSpace + 1, ',');
    if (comma != NULL)
        *comma = '.';

    if (sscanf(lastSpace + 1, "%lf", price) != 1)
        return PARSE_ERROR;
    *lastSpace = '\0';
    TrimLine(line);

    lastSpace = strrchr(line, ' ');
    if (lastSpace == NULL)
        return PARSE_ERROR;

    if (sscanf(lastSpace + 1, "%d", quantity) != 1)
        return PARSE_ERROR;
    *lastSpace = '\0';
    TrimLine(line);

    if (strlen(line) == 0 || strlen(line) >= MAX_NAME)
        return PARSE_ERROR;

    if (*quantity <= 0 || *price < 0)
        return PARSE_ERROR;

    strcpy(name, line);
    return SUCCESS;
}

int ReadReceiptFile(ReceiptPosition head, const char* fileName)
{
    FILE* file = NULL;
    char line[MAX_LINE] = "";
    char name[MAX_NAME] = "";
    int quantity = 0;
    double price = 0.0;
    int isValid = FALSE;
    int lineNumber = 1;
    ReceiptPosition newReceipt = NULL;
    ArticlePosition newArticle = NULL;

    file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Could not open file '%s'.\n", fileName);
        return FILE_OPEN_ERROR;
    }

    if (fgets(line, MAX_LINE, file) == NULL) {
        printf("File '%s' is empty.\n", fileName);
        fclose(file);
        return EMPTY_FILE_ERROR;
    }
    TrimLine(line);

    IsValidDate(line, &isValid);
    if (!isValid) {
        printf("File '%s': invalid date '%s'.\n", fileName, line);
        fclose(file);
        return INVALID_DATE_ERROR;
    }

    newReceipt = CreateReceipt(line, fileName);
    if (newReceipt == NULL) {
        fclose(file);
        return MALLOC_ERROR;
    }

    while (fgets(line, MAX_LINE, file) != NULL) {
        lineNumber++;
        TrimLine(line);

        if (strlen(line) == 0)
            continue;

        if (ParseArticleLine(line, name, &quantity, &price) != SUCCESS) {
            printf("File '%s', line %d: invalid article, skipped.\n", fileName, lineNumber);
            continue;
        }

        newArticle = CreateArticle(name, quantity, price);
        if (newArticle == NULL) {
            FreeArticles(&newReceipt->articlesHead);
            free(newReceipt);
            fclose(file);
            return MALLOC_ERROR;
        }

        InsertArticleSorted(&newReceipt->articlesHead, newArticle);
    }

    fclose(file);
    InsertReceiptSorted(head, newReceipt);

    return SUCCESS;
}

int ReadReceiptList(ReceiptPosition head, const char* listFileName)
{
    FILE* file = NULL;
    char line[MAX_LINE] = "";
    int status = SUCCESS;
    int loaded = 0;

    file = fopen(listFileName, "r");
    if (file == NULL) {
        printf("Could not open file '%s'.\n", listFileName);
        return FILE_OPEN_ERROR;
    }

    while (fgets(line, MAX_LINE, file) != NULL) {
        TrimLine(line);

        if (strlen(line) == 0)
            continue;

        status = ReadReceiptFile(head, line);

        if (status == MALLOC_ERROR) {
            fclose(file);
            return MALLOC_ERROR;
        }

        if (status == SUCCESS)
            loaded++;
        else
            printf("Receipt '%s' skipped.\n", line);
    }

    fclose(file);
    printf("Loaded receipts: %d\n", loaded);

    return SUCCESS;
}
