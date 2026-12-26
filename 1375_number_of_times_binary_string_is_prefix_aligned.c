/*
 * =====================================================================================
 *
 *       Filename:  1375_number_of_times_binary_string_is_prefix_aligned.c
 *
 *    Description:  number of times binary string is prefix aligned
 *
 *       Compiler:  gcc (Ubuntu 11.4.0-1ubuntu1~22.04.5) 11.4.0
 *
 *         Author:  Ian
 * =====================================================================================
 */

#define _GNU_SOURCE

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/param.h>

#define GET_FLIP(arr, index) ((arr)[index] == '1' ? '0' : '1')

static int get_maximum_val(int *arr, int arrSize) {

    int max_value = 0;

    for (int i = 0; i < arrSize; i++) {
        max_value = MAX(arr[i], max_value);
    }
    return max_value;
}

static char *create_cmp_str(int length, char unit) {

    char *ptr = NULL;

    ptr = calloc(length + 1, sizeof(*ptr));

    if (!ptr)
        return NULL;

    for (int i = 0; i < length; i++)
        ptr[i] = unit; 
    return ptr;
}

int numTimesAllBlue(int* flips, int flipsSize) {

    int length = 0, count = 0, remain = 0, prelen = 0;
    char *ptr = NULL, *cmp1 = NULL, *cmp0 = NULL;

    length = get_maximum_val(flips, flipsSize);
    cmp1 = create_cmp_str(length, '1');
    cmp0 = create_cmp_str(length, '0');
    ptr = create_cmp_str(length, '0');

    if (!cmp1 || !ptr || !cmp0) {
        goto EXIT_POINT;
    }

    for (int i = 0; i < flipsSize; i++) {

        ptr[flips[i]-1] = GET_FLIP(ptr, flips[i]-1);

        prelen = strspn(ptr, "1");
        remain = length - prelen; 

        if (memcmp(ptr, cmp1, prelen) || memcmp(&ptr[prelen], cmp0, remain))
            continue;
        count++;
    }

EXIT_POINT:;
    free(cmp1);
    free(cmp0);
    free(ptr);
    return count;
}
