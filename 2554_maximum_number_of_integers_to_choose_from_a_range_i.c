/*
 * =====================================================================================
 *
 *       Filename:  2554_maximum_number_of_integers_to_choose_from_a_range_i.c
 *
 *    Description:  maximum number of integers to choose from a range i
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

static void merge_process(int *arr, int head, int middle, int end) {

    int a1_size = (middle - head) + 1, a2_size = (end - middle);
    int a1[a1_size], a2[a2_size];
    int a1_index = 0, a2_index = 0, index = head;

    for (int i = 0; i < a1_size; i++) {
        a1[i] = arr[head + i]; 
    }

    for (int i = 0; i < a2_size; i++) {
        a2[i] = arr[middle + i + 1]; 
    }

    while (a1_index < a1_size && a2_index < a2_size) {
        if (a1[a1_index] < a2[a2_index]) {
            arr[index++] = a1[a1_index++];
        } else {
            arr[index++] = a2[a2_index++];
        }
    }

    while (a1_index < a1_size) {
        arr[index++] = a1[a1_index++];
    }

    while (a2_index < a2_size) {
        arr[index++] = a2[a2_index++];
    }
    return;
}

static void merge_sort(int *arr, int head, int end) {

    int middle = (head + end) / 2;

    if (head < end) {
        merge_sort(arr, head, middle);
        merge_sort(arr, middle+1, end);     
        merge_process(arr, head, middle, end);
    }
    return;
}

static int binary_search(int *arr, int head, int end, int target) {

    int middle = (head + end) / 2;
    int index = -1;

    if (head < end) {
        if (arr[middle] == target) {
            return middle;  
        } else if (arr[middle] > target) {
            index = binary_search(arr, head, middle, target);
        } else if (arr[middle] < target) {
            index = binary_search(arr, middle + 1, end, target);
        }
    }
    return index;
}

int maxCount(int* banned, int bannedSize, int n, int maxSum) {

    int sum = 0, count = 0;

    if (banned) {

        merge_sort(banned, 0, bannedSize-1);

        for (int v = 1; v <= n; v++) {
            if (binary_search(banned, 0, bannedSize, v) == -1) {
                if ((sum+v) <= maxSum) {
                    sum += v;
                    count++;
                }
            }    
        }    
    }
    return count;
}
