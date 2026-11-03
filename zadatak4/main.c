#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define SUCCESS 0
#define ALLOCATION_ERROR -1
#define NULL_POINTER_ERROR -2
#define READ_ERROR -3
#define FILE_ERROR -4
#define NO_ELEMENT_ERROR -5

#define MAX_BUFFER 1024

typedef struct _poly* Position;

typedef struct _poly {
    int coeff;
    int pow;
    Position next;

} Poly;

int CreateElement(int coeff, int pow, Position *element);
int ReadFromFile(char* filename, Position p1, Position p2);
int SortedInsert(Position p, Position element);
int Sum(Position p1, Position p2, Position result);
int Product(Position p1, Position p2, Position result);
int PrintList(Position p);
int FreeList(Position p);
int InsertAfter(Position p, Position newPoly);
int DeleteAfter(Position p);
int ParseBuffer(char* buffer, Position p);

int main(){
    Poly head1 = {.coeff = 0, .pow = 0, .next = NULL};
    Poly head2 = {.coeff = 0, .pow = 0, .next = NULL};
    Poly headSum = {.coeff = 0, .pow = 0, .next = NULL};
    Poly headProduct = {.coeff = 0, .pow = 0, .next = NULL};
    int status = 0;

    status = ReadFromFile("polinomi.txt", &head1, &head2);
    if (status == SUCCESS){
        printf("Polynomial 1:\n");
        PrintList(&head1);
        printf("Polynomial 2:\n");
        PrintList(&head2);

        status = Sum(&head1, &head2, &headSum);
    }

    if (status == SUCCESS){
        printf("Sum:\n");
        PrintList(&headSum);

        status = Product(&head1, &head2, &headProduct);
    }

    if (status == SUCCESS){
        printf("Product:\n");
        PrintList(&headProduct);
    }

    FreeList(&head1);
    FreeList(&head2);
    FreeList(&headSum);
    FreeList(&headProduct);

    return status;
}

int CreateElement(int coeff, int pow, Position *element){
    Position poly = malloc(sizeof(Poly));
    if(!poly){
        printf("Memory allocation error\n");
        return ALLOCATION_ERROR;
    }

    poly->coeff = coeff;
    poly->pow = pow;
    poly->next = NULL;

    *element = poly;

    return SUCCESS;
}

int InsertAfter(Position p, Position newPoly){
    if(p == NULL || newPoly  == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }

    newPoly->next = p->next;
    p->next = newPoly;

    return SUCCESS;
}

int DeleteAfter(Position p){
    if(p == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    if(p->next == NULL){
       printf("No element after\n");
       return NO_ELEMENT_ERROR;
    }

    Position temp = p->next;
    p->next = temp->next;
    free(temp);

    return SUCCESS;
}

int PrintList(Position p){
    if(p == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    p = p->next;

    while(p != NULL){
        printf("%d %d\n", p->coeff, p->pow);
        p = p->next;
    }

    return SUCCESS;
}

int FreeList(Position p){
    if(p == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    
    while(p->next != NULL){
        DeleteAfter(p);
    }

    return SUCCESS;
}

int SortedInsert(Position p, Position element){
    if(p == NULL || element == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    int status = 0;

    while(p->next != NULL && element->pow < p->next->pow){
        p = p->next;        
    }

    if(p->next != NULL && element->pow == p->next->pow){
        p->next->coeff += element->coeff;
        free(element);
        if(p->next->coeff == 0){
            status = DeleteAfter(p);
            if(status != SUCCESS){
                printf("Failed to delete after\n");
                return status;
            }            
        }
        return SUCCESS;
    }

    status = InsertAfter(p, element);
    if(status != SUCCESS){
        printf("Failed to insert after\n");
        return status;
    }

    return SUCCESS;
}

int ReadFromFile(char* filename, Position p1, Position p2){
    FILE *fp = fopen(filename, "r");
    if(!fp){
        printf("Unable to open file\n");
        return FILE_ERROR;
    }
    int status = 0;
    char buffer[MAX_BUFFER] = {0};

    fgets(buffer, MAX_BUFFER, fp);
    status = ParseBuffer(buffer, p1);
    if(status != SUCCESS){
        fclose(fp);
        return status;
    }
    fgets(buffer, MAX_BUFFER, fp);
    status = ParseBuffer(buffer, p2);
    if(status != SUCCESS){
        fclose(fp);
        return status;
    }

    fclose(fp);
    return SUCCESS;
}

int ParseBuffer(char* buffer, Position p){
    if(p == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    Position newEl = NULL;
    char *help = buffer;
    int coeff = 0;
    int pow = 0;
    int space = 0;
    int status = 0;

    while (sscanf(help, "%d %d %n", &coeff, &pow, &space) == 2){
        status = CreateElement(coeff, pow, &newEl);
        if(status != SUCCESS){
            return status;
        }
        status = SortedInsert(p, newEl);
        if(status != SUCCESS){
            return status;
        }

        help += space;
        }

    return SUCCESS;
}

int Sum(Position p1, Position p2, Position result){
    p1 = p1->next;
    p2 = p2->next;
    int status = 0;
    Position el1 = NULL;
    Position el2 = NULL;

    while(p1 != NULL){
    status = CreateElement(p1->coeff, p1->pow, &el1);
    if (status != SUCCESS){
        return status;
    }
    status = SortedInsert(result, el1);
    if(status != SUCCESS){
        return status;
    }
    p1 = p1->next;
    }

    while(p2 != NULL){
    status = CreateElement(p2->coeff, p2->pow, &el2);
    if (status != SUCCESS){
        return status;
    }
    status = SortedInsert(result, el2);
    if(status != SUCCESS){
        return status;
    }
    p2 = p2->next;
    }
    return SUCCESS;
}

int Product(Position p1, Position p2, Position result){
    if(p1 == NULL || p2 == NULL || result == NULL){
        printf("Null pointer error\n");
        return NULL_POINTER_ERROR;
    }
    int status = 0;
    Position help1 = p1->next;
    Position help2 = p2->next;
    Position el = NULL;

    while(help1 != NULL){
        help2 = p2->next;
        while(help2 != NULL){
            status = CreateElement(help1->coeff * help2->coeff, help1->pow + help2->pow, &el);
            if(status != SUCCESS){
                return status;
            }
            status = SortedInsert(result, el);
            if(status != SUCCESS){
                return status;
            }
            help2 = help2->next;
        }
        help1 = help1->next;
    }


    return SUCCESS;
}




