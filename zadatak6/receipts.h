#ifndef RECEIPTS_H
#define RECEIPTS_H

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS             0
#define FILE_OPEN_ERROR    -1
#define MALLOC_ERROR       -2
#define EMPTY_FILE_ERROR   -3
#define INVALID_DATE_ERROR -4
#define PARSE_ERROR        -5
#define INPUT_ERROR        -6

#define MAX_LINE        256
#define MAX_NAME        64
#define MAX_FILE_NAME   128
#define DATE_LENGTH     10
#define DATE_SIZE       (DATE_LENGTH + 1)
#define MONTH_LENGTH    7
#define MONTH_SIZE      (MONTH_LENGTH + 1)

#define RECEIPT_LIST_FILE "racuni.txt"
#define MIN_DATE          "0000-01-01"
#define MAX_DATE          "9999-12-31"
#define PRICE_EPSILON     0.001
#define PERCENT           100.0
#define MIN_TIMES_BOUGHT  2
#define TRUE              1
#define FALSE             0
#define MIN_MONTH         1
#define MAX_MONTH         12
#define MIN_DAY           1
#define MAX_DAY           31

#define MENU_EXIT           0
#define MENU_PRINT_ALL      1
#define MENU_QUERY          2
#define MENU_MOST_EXPENSIVE 3
#define MENU_MONTHLY        4
#define MENU_PRICE_HISTORY  5
#define MENU_INFLATION      6
#define MENU_COMPARE        7

typedef struct _article* ArticlePosition;
typedef struct _article {
    char name[MAX_NAME];
    int quantity;
    double price;
    ArticlePosition next;
} Article;

typedef struct _receipt* ReceiptPosition;
typedef struct _receipt {
    char date[DATE_SIZE];
    char fileName[MAX_FILE_NAME];
    Article articlesHead;
    ReceiptPosition next;
} Receipt;

typedef struct _priceChange* PriceChangePosition;
typedef struct _priceChange {
    char name[MAX_NAME];
    double firstPrice;
    double lastPrice;
    double percentChange;
    int timesBought;
    PriceChangePosition next;
} PriceChange;

int TrimLine(char* line);
int IsValidDate(const char* date, int* isValid);
int ReadLine(const char* prompt, char* buffer, int size);
int ReadDate(const char* prompt, char* date);

ArticlePosition CreateArticle(const char* name, int quantity, double price);
ReceiptPosition CreateReceipt(const char* date, const char* fileName);
PriceChangePosition CreatePriceChange(const char* name, double price);
int InsertArticleSorted(ArticlePosition head, ArticlePosition newArticle);
int InsertReceiptSorted(ReceiptPosition head, ReceiptPosition newReceipt);

int ParseArticleLine(char* line, char* name, int* quantity, double* price);
int ReadReceiptFile(ReceiptPosition head, const char* fileName);
int ReadReceiptList(ReceiptPosition head, const char* listFileName);

int CalculateReceiptTotal(ReceiptPosition receipt, double* total);
int PrintReceipt(ReceiptPosition receipt);
int PrintAllReceipts(ReceiptPosition head);
int QueryArticle(ReceiptPosition head, const char* name, const char* from, const char* to,
                 double* totalMoney, int* totalQuantity, int* receiptCount);

int FindMostExpensiveReceipt(ReceiptPosition head, char* date, char* fileName, double* total);
int PrintMonthlyReport(ReceiptPosition head);
int PrintPriceHistory(ReceiptPosition head, const char* name);
int UpdatePriceChange(PriceChangePosition head, const char* name, double price);
int SortByPercentChange(PriceChangePosition head);
int PrintInflationReport(ReceiptPosition head);
ReceiptPosition FindReceiptByFileName(ReceiptPosition head, const char* fileName);
int CompareReceipts(ReceiptPosition first, ReceiptPosition second);

int HandleQuery(ReceiptPosition head);
int HandleMostExpensive(ReceiptPosition head);
int HandlePriceHistory(ReceiptPosition head);
int HandleCompare(ReceiptPosition head);
int PrintMenu(void);
int ReadMenuChoice(int* choice);

int FreeArticles(ArticlePosition head);
int FreeReceipts(ReceiptPosition head);
int FreePriceChanges(PriceChangePosition head);

#endif
