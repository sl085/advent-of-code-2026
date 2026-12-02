/*
 *  [Advent of Code 2026]
 *  
 *  Day 1: Dusty Shed
 *
 *  Take an input of integer IDs and returns the three most common IDs.
 * 
 *  Those three IDs are then multiplied to get code.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 10


struct ListNode {
    int id;
    int count;
    struct ListNode *next;
} ListNode;

int *createIDArary(FILE *file, size_t *count) {
    // line buffer
    char buffer[MAX_STR_LEN] = "";

    size_t numCount = 0;

    int (*IDArray)[1] = {0};
    int id;
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        id = strtol(buffer, NULL, 10);
        realloc(IDArray, ++numCount * sizeof(int));
        *IDArray[numCount - 1] = id;
    }

    *count = numCount;
    return IDArray;
}


static int compareIDs(const void *ID1, const void *ID2) {
    const int *id1 = ID1;
    const int *id2 = ID2;

    if (*id1 < *id2)
        return 1;
    else if (*id1 > *id2)
        return -1;
    else
        return 0;
}


int *getCommonIDs(int *array, size_t count) {
    // stores the three most common ids
    int common[3];

    struct ListNode *currID = malloc(sizeof(struct ListNode));
    struct ListNode *nextID = malloc(sizeof(struct ListNode));
    struct ListNode *head = NULL;


    qsort(array, count, sizeof(int), compareIDs);
    
    for (int i = 0; i < count; i++) {
        currID->id = array[i];
        currID->count = 1;
        currID->next = NULL;
        
        if (head == NULL) {
            head = currID;
            continue;
        }
        nextID = head;
        while (nextID->next != NULL) {
            nextID = nextID->next;

            if (nextID->id == currID->id) {
                nextID->count++;
                continue;
            }
            else if (nextID->next == NULL)
                nextID->next = currID;
                continue;
            
        }
        
        
        
    }

    return common;
}




int main(void) {
    FILE *input = fopen("./inputs/day1_input", "r");

    int num_count = 0;
    int *IDarr = createIDArary(input, &num_count);
    int *common = getCommonIDs(IDarr,&num_count);

    int a = common[0], b = common[0], c= common[0];

    printf("Common IDs: %d %d %d\n", common[0], common[1], common[2]);
    printf("Code from multiplying: %d", a * b * c);
    return 0;
}