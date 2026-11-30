/*
 * =====================================================================================
 *
 *       Filename:  2559_count_vowel_strings_in_ranges.c
 *
 *    Description:  count vowel strings in ranges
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
#include <stdbool.h>
#include <stdint.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

#define isvowel(ch) ((ch) == 'a' || (ch) == 'e' || (ch) == 'i' || (ch) == 'o' || (ch) == 'u') 

typedef struct {
    uint32_t *rcounts; 
    uint32_t rindex; 
    uint32_t rsize;
} vowel_range_t; 

static bool check_vowels(char *str, int len) {

    if (!len || !str)
        return false;  

    return isvowel(str[0]) && isvowel(str[len-1]);
}

static bool vowel_range_init(vowel_range_t *obj, uint32_t size) {

    if (!obj)
        return false;

    obj->rcounts = calloc(size, sizeof(*obj->rcounts)); 

    if (!obj->rcounts)
        return false;

    obj->rsize = size; 
    obj->rindex = 0;

    return true;
}

static bool vowel_range_collect(vowel_range_t *obj, char **words, int wsize) {

    int count = 0;

    if (!obj || !words)
        return false;

    for (int i = 0; i < wsize; i++) {
        if (check_vowels(words[i], strlen(words[i]))) {
            count++;       
        }
        obj->rcounts[obj->rindex++] = count;
        printf("[%s] count [%d] : %d\n", __func__, obj->rindex-1, obj->rcounts[obj->rindex-1]);
    }
    return true;
}

static void vowel_range_query(vowel_range_t *obj, int **queries, int queriesSize, int *result) {

    int start = 0, end = 0;

    if (!obj || !queries || !result) 
        return;

    for (int i = 0; i < queriesSize; i++) {

        start = queries[i][0];
        end = queries[i][1];

        if (start) {
            result[i] = obj->rcounts[end] - obj->rcounts[start-1]; 
        } else {
            result[i] = obj->rcounts[end];
        }
    }    

    return;
}

static void vowel_range_free(vowel_range_t *obj) {

    if (!obj)
        return; 

    free(obj->rcounts);
    memset(obj, 0, sizeof(*obj));

    return;
}

int* vowelStrings(char** words, int wordsSize, int** queries, int queriesSize, int* queriesColSize, int* returnSize) {

    vowel_range_t obj = {0};
    int *result = NULL;

    if (wordsSize && queriesSize) {

        vowel_range_init(&obj, wordsSize);
        result = calloc(queriesSize, sizeof(*result));   

        vowel_range_collect(&obj, words, wordsSize);
        vowel_range_query(&obj, queries, queriesSize, result);

        *returnSize = queriesSize;
        vowel_range_free(&obj);
    }
    return result;
}
