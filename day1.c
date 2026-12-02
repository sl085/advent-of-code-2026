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
#define TEST_PATH "./inputs/test"
#define PATH "./inputs/day1_input"

int *createIDArary(FILE *file, size_t *count) {
    // line buffer
    char buffer[MAX_STR_LEN] = "";

    size_t numCount = 0;

    int *IDArray = malloc(sizeof(int));
    int id;
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        id = strtol(buffer, NULL, 10);
        IDArray = realloc(IDArray, ++numCount * sizeof(int));
        IDArray[numCount - 1] = id;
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


int *getMostCommon(int *array, size_t count) {
    // stores the three most common ids
    int *commonArr = NULL;
    int common[3] = {0};
    int occurances[3] = {0};

    int *lstep = array; // large step
    int *sstep = array; // small step
    size_t occurance_count;

    int *end = sstep + count - 1;

    qsort(array, count, sizeof(int), compareIDs);

    while (sstep != end) {
        if (*lstep == *sstep)
            sstep++;
        else if (*lstep != *sstep || sstep == end) {
            occurance_count = (size_t)(sstep - lstep);

            for (int i = 0; i < 3; i++) {
                if (occurance_count <= occurances[i]) {
                    continue;
                }
                else {
                    if (i == 0) {
                        occurances[i + 2] = occurances[i + 1];
                        common[i + 2] = common[i + 1];
                        occurances[i + 1] = occurances[i];
                        common[i + 1] = common[i];
                    }
                    else if (i == 1) {
                        occurances[i + 1] = occurances[i];
                        common[i + 1] = common[i];
                    }
                    occurances[i] = occurance_count;
                    common[i] = *lstep;
                    break;
                }
            }
            lstep = sstep;
        }
    }
    commonArr = common;
    return commonArr;
}

int *getLeastCommon(int *array, size_t count) {
    // stores the three most common ids
    int *commonArr = NULL;
    int common[3] = {0};
    int occurances[3] = {count, count, count};

    int *lstep = array; // large step
    int *sstep = array; // small step
    size_t occurance_count;

    int *end = sstep + count;

    qsort(array, count, sizeof(int), compareIDs);

    while (sstep != end) {
        if (*lstep == *sstep)
            sstep++;
        else if (*lstep != *sstep || sstep == end) {
            occurance_count = (size_t)(sstep - lstep);

            for (int i = 0; i < 3; i++) {
                if (occurance_count > occurances[i]) {
                    continue;
                }
                else {
                    if (i == 0) {
                        occurances[i + 2] = occurances[i + 1];
                        common[i + 2] = common[i + 1];
                        occurances[i + 1] = occurances[i];
                        common[i + 1] = common[i];
                    }
                    else if (i == 1) {
                        occurances[i + 1] = occurances[i];
                        common[i + 1] = common[i];
                    }
                    occurances[i] = occurance_count;
                    common[i] = *lstep;
                    break;
                }
            }
            lstep = sstep;
        }
    }
    commonArr = common;
    return commonArr;
}

int main(void) {
    FILE *input = fopen(PATH, "r");
    size_t num_count = 0;
    int option;

    int *IDarr = createIDArary(input, &num_count);
    int a, b, c;
    
    fclose(PATH);

    printf("Choose an option:\n 1. Most Common\n 2. Least Common\nOption: ");
    scanf("%d", &option);

    switch (option) {
        case 1:
            printf("Most Common Selected\n");
            int *mostCommon = getMostCommon(IDarr, num_count);
            a = mostCommon[0], b = mostCommon[1], c = mostCommon[2];
            break;
        case 2:
            printf("Least Common Selected\n");
            int *leastCommon = getLeastCommon(IDarr, num_count);
            a = leastCommon[0], b = leastCommon[1], c = leastCommon[2];
            break;
        default:
            break;
    }

    printf("Common IDs: %d %d %d\n", a, b, c);
    printf("Code from multiplying: %d", a * b * c);
    return 0;
}