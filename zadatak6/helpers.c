#include "receipts.h"

int TrimLine(char* line)
{
    int length = (int)strlen(line);

    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r' ||
                          line[length - 1] == ' '  || line[length - 1] == '\t')) {
        line[length - 1] = '\0';
        length--;
    }

    return SUCCESS;
}

int IsValidDate(const char* date, int* isValid)
{
    int i = 0;
    int month = 0;
    int day = 0;

    *isValid = FALSE;

    if ((int)strlen(date) != DATE_LENGTH)
        return SUCCESS;

    for (i = 0; i < DATE_LENGTH; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-')
                return SUCCESS;
        }
        else if (date[i] < '0' || date[i] > '9') {
            return SUCCESS;
        }
    }

    month = (date[5] - '0') * 10 + (date[6] - '0');
    day   = (date[8] - '0') * 10 + (date[9] - '0');

    if (month < MIN_MONTH || month > MAX_MONTH || day < MIN_DAY || day > MAX_DAY)
        return SUCCESS;

    *isValid = TRUE;
    return SUCCESS;
}

int ReadLine(const char* prompt, char* buffer, int size)
{
    int c = 0;

    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL)
        return INPUT_ERROR;

    if (strchr(buffer, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    TrimLine(buffer);
    return SUCCESS;
}

int ReadDate(const char* prompt, char* date)
{
    char buffer[MAX_LINE] = "";
    int isValid = FALSE;

    while (!isValid) {
        if (ReadLine(prompt, buffer, MAX_LINE) != SUCCESS)
            return INPUT_ERROR;

        IsValidDate(buffer, &isValid);
        if (!isValid)
            printf("Invalid date, use format YYYY-MM-DD.\n");
    }

    strcpy(date, buffer);
    return SUCCESS;
}
