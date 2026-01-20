#ifndef SNAKE_H
#define SNAKE_H

/* A linked list for snake segments. Each segment has an x,y position. */
typedef struct SnakeSegment{
    int x,y;    //position of the cell
    struct SnakeSegment* next;
}SnakeSegment;

/* Holds the snake's head pointer, length, score and direction. */
typedef struct {
    SnakeSegment* head;
    int length;
    int score;
    int dx; //movement direction
    int dy; // movement direction
}Snake;

/* Create a new snake starting at (start_x, start_y) */
Snake* createSnake(int startX, int startY);


/* Free all memory used by a snake */
void freeSnake(Snake* s);

/* Move the snake forward by one cell in its current direction */
void moveSnake(Snake* s, int grow);

/* Change snake direction  */
void setSnakeDirection(Snake* s, int dx, int dy);

#endif
