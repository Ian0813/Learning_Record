/*
 * =====================================================================================
 *
 *       Filename:  3567_minimum_absolute_difference_in_sliding_submatrix.c
 *
 *    Description:  minimum absolute difference in sliding submatrix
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
#include <math.h>
#include <sys/param.h>

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */

static void swap(int *v1, int *v2) {

    int temp = *v1;

    *v1 = *v2;
    *v2 = temp;
    return;
}

static void quick_sort(int *arr, int head, int end) {

    int last = head, tail = end;

    if (head < end) {

        while (last < tail) {
            if (arr[head] > arr[tail]) {
                last++;
                swap(&arr[last], &arr[tail]);
                continue;
            }
            tail--;
        }
        swap(&arr[last], &arr[head]);
        quick_sort(arr, head, last-1);
        quick_sort(arr, last+1, end);
    }
    return;
}

static int retrieve_min_absdiff(int **grid, int row, int col, int length, int rowSize, int colSize, int *arr) {

    int value = INT_MAX, index = 0, arrlen = 0; 

    for (int i = row, rcount = length; rcount && i < rowSize; i++, rcount--) {
        for (int j = col, ccount = length; ccount && j < colSize; j++, ccount--) {
            printf("%d ", grid[i][j]);
            arr[index++] = grid[i][j];
        }
        putchar('\n');
    }

    arrlen = length * length;
    quick_sort(arr, 0, arrlen-1);

    for (int i = 1; i < arrlen; i++) {
        if (arr[i] != arr[i-1]) 
            value = MIN(abs(arr[i]-arr[i-1]), value);
    }
    return value == INT_MAX ? 0 : value;
}    

int** minAbsDiff(int** grid, int gridSize, int* gridColSize, int k, int* returnSize, int** returnColumnSizes) {

    int *temp_arr = NULL, temp_len = 0;
    int **result = NULL;

    if (!grid || !gridColSize)
        return NULL;

    *returnSize = 0;
    (*returnColumnSizes) = calloc(gridSize, sizeof(int));
    temp_arr = calloc(k * k, sizeof(int));

    result = calloc(gridSize, sizeof(int *));
    for (int i = 0; i < gridSize; i++) {
        result[i] = calloc(*gridColSize, sizeof(int));
    }

    for (int i = 0; (i+(k-1)) < gridSize; i++) {
        for (int j = 0; (j+(k-1)) < *gridColSize; j++) {
            result[*returnSize][(*returnColumnSizes)[*returnSize]] = retrieve_min_absdiff(grid, i, j, k, gridSize, *gridColSize, temp_arr);
            (*returnColumnSizes)[*returnSize]++;
        }
        *returnSize += 1;
    }    

    free(temp_arr);
    return result;
}
