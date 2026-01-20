#include <stdio.h>
#include <stdlib.h>
#include "game.h"

Board* createBoard(int w, int h){
    Board* b = (Board*)malloc(sizeof(Board));
    b->width = w;
    b->height = h;
    b->cells = (CellType**)malloc(h * sizeof(CellType*));
    for(int i = 0; i < h; i++){
        b->cells[i] = (CellType*)malloc(w * sizeof(CellType));
    }
    clearBoard(b);
    return b;
}


void freeBoard(Board* b){
    for(int i = 0; i < b->height; i++){
        free(b->cells[i]);
    }
    free(b->cells);
    free(b);
}

void clearBoard(Board* b){
    for(int y = 0; y < b->height; y++){
        for(int x = 0; x < b->width; x++){
            b->cells[y][x] = CELL_EMPTY;
        }
    }
}

void placeApple(Board* b, int *ax, int *ay){
    int x,y;
    do
    {
        x = rand() % b->width;
        y = rand() % b->height;
    } while (b->cells[y][x]!= CELL_EMPTY);
    b->cells[y][x] = CELL_APPLE;
    *ax = x;
    *ay = y;
}

void placeSnakes(Board* b, Snake* s1, Snake* s2, int twoPlayer){
    SnakeSegment* seg = s1->head;
    while(seg){
        if(seg->x>= 0 && seg->x < b->width && seg->y >= 0 && seg->y < b->height){
            b->cells[seg->y][seg->x] = CELL_SNAKE;
        }
        seg = seg->next;
    }

    if(twoPlayer && s2){
        seg = s2->head;
        while(seg){
             if (seg->x>=0 && seg->x<b->width && seg->y>=0 && seg->y<b->height){
                b->cells[seg->y][seg->x]=CELL_SNAKE;
             }
             seg = seg->next;
        }
    }
}

int checkCollision(Board* b, Snake* s1, Snake* s2, int twoPlayer){
    int x= s1->head->x;
    int y = s1->head->y;

    if(x<0||y<0||x>=b->width||y>=b->height) return 1;
    SnakeSegment* seg = s1->head->next;
    while(seg){
        if(seg->x==x && seg->y==y){
            return 1;
        }
        seg= seg->next;
    }

    if(twoPlayer && s2){
        seg = s2->head;
        while(seg){
            if(seg->x == x && seg->y == y){
                return 1;
            }
            seg = seg->next;
        }
    }

    return 0;
}

int checkAppleEaten(Board* b, Snake* s){
    int x = s->head->x;
    int y = s->head->y;

    if(x>=0 && y>= 0 && x<b->width && y <b->height){
        if(b->cells[y][x] == CELL_APPLE){
            s->score += 10;
            return 1;
        }
    }
    return 0;
}

int applesOnBoard(Board* b){
    int count = 0;
    for(int y = 0; y < b->height; y++){
        for(int x = 0; x < b->width; x++){
            if(b->cells[y][x] == CELL_APPLE){
                count++;
            }
        }
    }

    return count;
}


