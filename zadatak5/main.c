#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FILE_ERROR -1
#define ALLOCATION_ERROR -2
#define READ_ERROR -3
#define EMPTY_STACK -4
#define DIVISION_BY_ZERO -5
#define UNKNOWN_OPERATOR -6
#define INVALID_EXPRESSION -7

#define MAX_LINE 1024
#define DELIMITERS " \t\n"
#define FILE_NAME "postfix.txt"

typedef struct _node {
    double value;
    struct _node *next;
} Node;

int Push(Node *head, double value);
int Pop(Node *head, double *value);
int FreeStack(Node *head);
int ReadExpression(char *filename, char *buffer, int size);
int Calculate(double left, double right, char operation, double *result);
int EvaluatePostfix(Node *head, char *expression, double *result);

int main() {
    Node head = { .value = 0, .next = NULL };
    char expression[MAX_LINE] = { 0 };
    double result = 0;
    int status = SUCCESS;

    status = ReadExpression(FILE_NAME, expression, MAX_LINE);
    if (status != SUCCESS) {
        return status;
    }

    printf("Expression: %s\n", expression);

    status = EvaluatePostfix(&head, expression, &result);
    if (status == SUCCESS) {
        printf("Result: %.2f\n", result);
    }

    FreeStack(&head); 
    return status;
}

int Push(Node *head, double value) {
    Node *newNode = NULL;

    newNode = malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation error!\n");
        return ALLOCATION_ERROR;
    }

    newNode->value = value;
    newNode->next = head->next;
    head->next = newNode;

    return SUCCESS;
}

int Pop(Node *head, double *value) {
    Node *toDelete = NULL;

    if (head->next == NULL) {
        printf("Stack is empty, not enough operands!\n");
        return EMPTY_STACK;
    }

    toDelete = head->next;
    *value = toDelete->value;
    head->next = toDelete->next;
    free(toDelete);

    return SUCCESS;
}

int FreeStack(Node *head) {
    Node *toDelete = NULL;

    while (head->next != NULL) {
        toDelete = head->next;
        head->next = toDelete->next;
        free(toDelete);
    }

    return SUCCESS;
}

int ReadExpression(char *filename, char *buffer, int size) {
    FILE *fp = NULL;

    fp = fopen(filename, "r");
    if (!fp) {
        printf("Error opening file!\n");
        return FILE_ERROR;
    }

    if (!fgets(buffer, size, fp)) {
        printf("File is empty!\n");
        fclose(fp);
        return READ_ERROR;
    }

    fclose(fp);
    buffer[strcspn(buffer, "\n")] = '\0';

    return SUCCESS;
}

int Calculate(double left, double right, char operation, double *result) {
    switch (operation) {
    case '+':
        *result = left + right;
        break;
    case '-':
        *result = left - right;
        break;
    case '*':
        *result = left * right;
        break;
    case '/':
        if (right == 0) {
            printf("Division by zero!\n");
            return DIVISION_BY_ZERO;
        }
        *result = left / right;
        break;
    default:
        printf("Unknown operator: %c\n", operation);
        return UNKNOWN_OPERATOR;
    }

    return SUCCESS;
}

int EvaluatePostfix(Node *head, char *expression, double *result) {
    char *token = NULL;
    double number = 0;
    double left = 0;
    double right = 0;
    double partial = 0;
    int consumed = 0;
    int status = SUCCESS;

    token = strtok(expression, DELIMITERS);
    while (token != NULL) {
        consumed = 0;

        if (sscanf(token, "%lf%n", &number, &consumed) == 1 && token[consumed] == '\0') {
            status = Push(head, number);
            if (status != SUCCESS) {
                return status;
            }
        }
        else {
            if (strlen(token) != 1) {
                printf("Unknown token: %s\n", token);
                return UNKNOWN_OPERATOR;
            }

            status = Pop(head, &right); 
            if (status != SUCCESS) {
                return status;
            }

            status = Pop(head, &left);  
            if (status != SUCCESS) {
                return status;
            }

            status = Calculate(left, right, token[0], &partial);
            if (status != SUCCESS) {
                return status;
            }

            status = Push(head, partial);
            if (status != SUCCESS) {
                return status;
            }
        }

        token = strtok(NULL, DELIMITERS);
    }

    status = Pop(head, result);
    if (status != SUCCESS) {
        return status;
    }

    if (head->next != NULL) {
        printf("Invalid expression - too many operands!\n");
        return INVALID_EXPRESSION;
    }

    return SUCCESS;
}

