/*
 * =====================================================================================
 *
 *       Filename:  2904_shortest_and_lexicographically_smallest_beautiful_string.c
 *
 *    Description:  2904 shortest and lexicographically smallest beautiful string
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
#include <stdbool.h>

#define GET_RANGE(s, e) (((e)-(s))+1)
#define MAXLEN 100

typedef struct {
    int start;
    int end;
} range_t;

static void get_one_indices(char *s, int slen, int *one_indicate, int *index) {

    if (!one_indicate || !index)
        return;

    for (int i = 0; i < slen; i++) {
        if (s[i] == '1') {
            one_indicate[*index] = i;
            *index += 1;
        }
    }
    return;
}

static bool get_substr(char *s, int start, int end, range_t *substr, int k) {

    int count = 0;
    bool rc = false;

    if (!s || !substr)
        return false;

    substr->start = start;

    for (int i = start; i < end; i++) {
        if (s[i] == '1')
            count++;

        if (count == k) {
            substr->end = i;
            rc = true;
            break;
        }
    }
    return rc;
}

static int comparison_small(char *s1, char *s2, int len) {

    int index = -1;

    for (int i = 0; i < len; i++) {
        if (s1[i] != s2[i]) {
            index = i;
            break;
        }
    }

    if (index == -1)
        return 0;
    return s1[index] == '0' ? 1 : -1;
}

char* shortestBeautifulSubstring(char* s, int k) {

    int *one_indicate = NULL, indicate_len = 0, slen = 0, sub_rlen = 0, min_rlen = 0;
    char *result = NULL, *temp_str = NULL;
    range_t substr = {.start = 0, .end = 0}, min_range = {.start = 0, .end = MAXLEN};

    if (s) {

        slen = strlen(s);
        one_indicate = calloc(slen, sizeof(int));
        result = calloc(slen, sizeof(int));
        temp_str = calloc(slen, sizeof(int));

        get_one_indices(s, slen, one_indicate, &indicate_len);

        for (int i = 0; i < indicate_len; i++) {
            if ((indicate_len - i) < k)
                break;

            if (!get_substr(s, one_indicate[i], slen, &substr, k))
                continue;

            sub_rlen = GET_RANGE(substr.start, substr.end);
            min_rlen = GET_RANGE(min_range.start, min_range.end);

            if (sub_rlen < min_rlen) {
                memcpy(&min_range, &substr, sizeof(range_t));
                min_rlen = GET_RANGE(min_range.start, min_range.end);
                memset(temp_str, 0, strlen(temp_str));
                memset(result, 0, strlen(result));
                memcpy(temp_str, &s[one_indicate[i]], min_rlen);
                memcpy(result, temp_str, min_rlen);
            } else if (sub_rlen == min_rlen) {
                memset(temp_str, 0, strlen(temp_str));
                memcpy(temp_str, &s[one_indicate[i]], sub_rlen);

                if (comparison_small(result, temp_str, sub_rlen) < 0) {
                    memcpy(result, temp_str, sub_rlen);
                }
            }

            if (min_rlen == k) {
                break;
            }
        }
    }
    return result;
}
