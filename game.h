#ifndef GAME_H
#define GAME_H

#include "snake.h"

typedef enum{
    CELL_EMPTY,
    CELL_APPLE,
    CELL_SNAKE
}CellType;

typedef struct{
    int width;
    int height;
    CellType** cells;
}Board;

Board* createBoard(int w, int h);
void freeBoard(Board* b);
void clearBoard(Board* b);
void placeApple(Board* b, int *ax, int* ay);
void placeSnakes(Board* b , Snake* s1, Snake* s2, int twoPlayer);
int checkCollision(Board* b, Snake* s1, Snake* s2, int twoPlayer);
int checkAppleEaten(Board* b, Snake* s);
int applesOnBoard(Board* b);

#endif

