/*
 * =====================================================================================
 *
 *       Filename:  3483_unique_3_digit_even_numbers.c
 *
 *    Description:  3483 unique 3 digit even numbers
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
#include <limits.h>

#define TABLE_SIZE 1000

typedef struct {
    int table[TABLE_SIZE];
    int count;
} digits_table_t; 

int totalNumbers(int* digits, int digitsSize) {

    digits_table_t tracer = {0};
    char numstr[sizeof(int)*CHAR_BIT] = {0};
    int number = 0; 

    for (int i = 0; i < digitsSize; i++) {

        if (!digits[i]) 
            continue;

        for (int j = 0; j < digitsSize; j++) {

            if (i == j) 
                continue;

            for (int k = 0; k < digitsSize; k++) {

                if (i == k || j == k) 
                    continue;

                sprintf(numstr, "%d%d%d", digits[i], digits[j], digits[k]);
                number = strtol(numstr, NULL, 10);

                if (!tracer.table[number] && (!(number%2))) {
                    tracer.count++;
                    tracer.table[number] = 1;
                }
            }
        }
    }
    return tracer.count;
}
