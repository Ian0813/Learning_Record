/*
 * =====================================================================================
 *
 *       Filename:  3411_maximum_subarray_with_equal_products.c
 *
 *    Description:  maximum subarray with equal products
 *
 *       Compiler:  gcc (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0
 *
 *         Author:  Ian
 * =====================================================================================
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <sys/param.h>
#include <stdbool.h>

#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof(*arr))

static uint32_t get_gcd(int v1, int v2) {

    uint32_t gcd = 1U;
    int maxval = 0, minval = 0;

    maxval = MAX(v1, v2);
    minval = MIN(v1, v2);

    if (maxval % minval)
        gcd = get_gcd(minval, maxval % minval);
    else
        gcd = minval;
    return gcd;
}

static uint32_t get_lcm(int *nums, int numsSize, int maxval) {

    uint32_t lcm = maxval;

    for (int flag = 1; flag; flag = 1) {
        for (int i = 0; i < numsSize; i++) {
            if (lcm % nums[i]) {
                flag = 0;
                break;
            }
        }

        if (flag)
            break; 
        lcm += maxval;    
    }
    return lcm;
}

static void retrieve_arrlen(int *nums, int start, int end, int prod, int gcd, int maxval, int *length) {

    int lcm = 0;

    lcm = get_lcm(&nums[start], (end - start) + 1, maxval);

    if (prod == (gcd * lcm)) {
        *length = MAX(*length, (end - start) + 1); 
    }
    return; 
}

static int retrieve_subarray(int *nums, int numsSize) {

    int gcd = 0, length = 0, maxval = 0;
    int stop_index = 0; 
    unsigned int prod = 1U; 

    for (int i = 0; i < numsSize; i++) {

        if (length >= (numsSize-i))
            break;

        for (int j = i; j < numsSize; j++) {

            printf("%d :\n", nums[j]);
            prod *= nums[j];

            maxval = MAX(maxval, nums[j]);

            for (int k = j+1; k < numsSize; k++, stop_index = k) {

                if (k == j+1) {
                    gcd = get_gcd(nums[k], nums[j]);
                } else if (gcd != get_gcd(nums[k], nums[j])) {
                    break;
                }

                prod *= nums[k];
                maxval = MAX(maxval, nums[k]);
                retrieve_arrlen(nums, j, k, prod, gcd, maxval, &length);
            }

            retrieve_arrlen(nums, j, stop_index-1, prod, gcd, maxval, &length);

            prod = 1U;
            maxval = 0;
        }
    }
    return length;
}

int maxLength(int* nums, int numsSize) {

    int maxlen = 0;

    maxlen = retrieve_subarray(nums, numsSize);

    return maxlen;
}

int main(void) {

    int maxval = 0;    
    int arr[] = {1, 2, 1, 2, 1, 10};

    for (int i = 0; i < ARRAY_SIZE(arr); i++) {
        maxval = MAX(arr[i], maxval); 
        for (int j = i+1; j < ARRAY_SIZE(arr); j++) {
            maxval = MAX(arr[j], maxval); 
            printf("lcm (%d, %d): %d\n", i, j, get_lcm(&arr[i], (j - i) + 1, maxval)); 
        }
        maxval = 0;
    }
    return EXIT_SUCCESS;
}

