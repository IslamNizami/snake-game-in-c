#include <stdio.h>
#include <stdlib.h>
#include "snake.h"

Snake* createSnake(int startX, int startY){
    Snake* s = (Snake*)malloc(sizeof(Snake));
    if(!s){
        return NULL;
    }

    s->head = (SnakeSegment*)malloc(sizeof(SnakeSegment));
    if(!s->head){
        free(s);
        return NULL;
    }

    s->head->x = startX;
    s->head->y = startY;
    s->head->next = NULL;
    s->length = 1;
    s->dx = 1;
    s->dy = 0;
    return s;
}

void freeSnake(Snake* s){
    SnakeSegment *cur = s->head;
    while(cur){
        SnakeSegment *temp = cur;
        cur = cur->next;
        free(temp);
    }
    free(s);
}

void moveSnake(Snake* s, int grow){

    //Compute new head position;
    int nx = s->head->x + s->dx;
    int ny = s->head->y + s->dy;

    //Insert new head segment
    SnakeSegment* newHead = (SnakeSegment*)malloc(sizeof(SnakeSegment));
    newHead->x = nx;
    newHead->y = ny;
    newHead->next = s->head;
    s->head = newHead;
    s->length++;

    // if not growing remove tail
    if(!grow){
        SnakeSegment* cur = s->head;
        while(cur->next && cur->next->next) {
            cur = cur ->next;
        }
        free(cur->next);
        cur->next= NULL;
        s->length--;
    }
}

void setSnakeDirection(Snake* s, int dx, int dy){
    s->dx = dx;
    s->dy = dy;
}
