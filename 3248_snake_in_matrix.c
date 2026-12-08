/*
 * =====================================================================================
 *
 *       Filename:  3248_snake_in_matrix.c
 *
 *    Description:  3248 snake in matrix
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

typedef struct {
    int x;
    int y;
} coordinate_t;

typedef enum {
    DIR_UP = 'U',
    DIR_DOWN = 'D',
    DIR_RIGHT = 'R',
    DIR_LEFT = 'L',
} direction_t;

static void grid_movement(coordinate_t *point, direction_t d) {

    if (!point)
        return;

    switch (d) {
        case DIR_UP:
            point->x -= 1;
        break; 

        case DIR_DOWN:
            point->x += 1;
        break; 
        case DIR_RIGHT:
            point->y += 1;
        break; 
        case DIR_LEFT:
            point->y -= 1;
        break; 
    }
    return;
}

int finalPositionOfSnake(int n, char** commands, int commandsSize) {

    coordinate_t point = {0};        
    int rc = 0;

    for (int i = 0; i < commandsSize; i++) {
        grid_movement(&point, commands[i][0]);
    }

    rc = point.x * n + point.y; 
    return rc ;
}
