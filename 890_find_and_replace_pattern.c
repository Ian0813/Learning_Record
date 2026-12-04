/*
 * =====================================================================================
 *
 *       Filename:  890_find_and_replace_pattern.c
 *
 *    Description:  890 find and replace pattern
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

#define ALPHA_TABLE_LENGTH 255 

static bool check_is_matched(char *word, int wlen, char *pattern, int plen, bool *wflags) {

    char pmapping[ALPHA_TABLE_LENGTH] = {0}; 

    if (wlen != plen)
        return false;

    for (int i = 0; i < wlen; i++) {
        if (!wflags[word[i]] && !pmapping[pattern[i]]) {
            wflags[word[i]] = true;
            pmapping[pattern[i]] = word[i];
        } else if (word[i] != pmapping[pattern[i]]) {
            return false;
        }
    }
    return true;
}

char** findAndReplacePattern(char** words, int wordsSize, char* pattern, int* returnSize) {

    bool wflags[ALPHA_TABLE_LENGTH] = {0};
    int plen = 0;
    char **result = NULL;

    if (!words || !pattern || !returnSize)
        return NULL;

    *returnSize = 0; 
    result = calloc(wordsSize, sizeof(char *));
    plen = strlen(pattern);

    for (int i = 0; i < wordsSize; i++) {
        if (check_is_matched(words[i], strlen(words[i]), pattern, plen, wflags)) {
            result[*returnSize] = words[i];
            *returnSize += 1;
        }
        memset(wflags, 0, sizeof(wflags));
    }

    return result;
}
