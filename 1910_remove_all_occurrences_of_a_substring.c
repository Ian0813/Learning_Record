/*
 * =====================================================================================
 *
 *       Filename:  1910_remove_all_occurrences_of_a_substring.c
 *
 *    Description:  remove_all_occurrences_of_a_substring
 *
 *       Compiler:  gcc (Ubuntu 11.4.0-1ubuntu1~22.04.4) 11.4.0
 *
 *         Author:  Ian
 * =====================================================================================
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define CHECK_PLEN(i, plen, slen) ((i+(plen-1)) < slen) 

char* removeOccurrences(char* s, char* part) {

    char *content = NULL;
    int slen = 0, plen = 0, clen = 0;
    bool flag = false;

    if (s) {

        slen = strlen(s);
        plen = strlen(part);
        content = calloc(slen + 1, sizeof(char));

        do {
            flag = false;
            for (int i = 0; i < slen; i++) {
                if (CHECK_PLEN(i, plen, slen) && !flag &&
                    !memcmp(&s[i], part, plen))
                {
                    i += (plen - 1);
                    flag = true;
                    continue;
                }
                content[clen++] = s[i];
            }
            memset(s, 0, slen);
            memcpy(s, content, clen);
            slen = clen;
            clen = 0;
        } while (flag);
        content[slen] = '\0';
    }
    return content;
}
