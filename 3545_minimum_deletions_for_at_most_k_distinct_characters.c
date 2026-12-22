/*
 * =====================================================================================
 *
 *       Filename:  3545_minimum_deletions_for_at_most_k_distinct_characters.c
 *
 *    Description:  3545 minimum deletions for at most k distinct characters
 *
 *       Compiler:  gcc (Ubuntu 11.4.0-1ubuntu1~22.04.5) 11.4.0
 *
 *         Author:  Ian
 * =====================================================================================
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>

#define ALPHABET_LEN 26
#define CH_TO_INDEX(ch) ((ch)-'a')
#define ARRLEN(arr) (sizeof(arr)/sizeof(*arr))

#define LEFT_INDEX(index) (((index) * 2) + 1)
#define RIGHT_INDEX(index) (((index) * 2) + 2)

static void swap(int *v1, int *v2) {

    int temp = *v1;

    *v1 = *v2; 
    *v2 = temp; 
    return;
}

static void minheap(int *arr, int arrlen, int index) {

    int rindex = 0, lindex = 0;

    rindex = RIGHT_INDEX(index);
    lindex = LEFT_INDEX(index);

    if (lindex < arrlen && arr[index] > arr[lindex]) {
        swap(&arr[index], &arr[lindex]);  
    }

    if (rindex < arrlen && arr[index] > arr[rindex]) {
        swap(&arr[index], &arr[rindex]);  
    }

    if (index)
        minheap(arr, arrlen, index-1);
    return;
}

int minDeletion(char* s, int k) {

    int table[ALPHABET_LEN] = {0};
    int  delete = 0, delete_count = 0, slen = 0, count = 0;

    if (!s)
        return 0;

    slen = strlen(s);

    for (int i = 0; i < slen; i++) {
        if (!table[CH_TO_INDEX(s[i])]) {
            count++;
        }
        table[CH_TO_INDEX(s[i])]++;
    }

    delete_count = count > k ? (count-k) : 0;

    for (int i = 0; i < ARRLEN(table); i++) {
        table[i] = !table[i] ? INT_MAX : table[i];
    }

    while (delete_count) {
        minheap(table, ARRLEN(table), ARRLEN(table)-1);
        delete_count--;
        delete += table[0];
        table[0] = INT_MAX;
    }

    return delete;
}
