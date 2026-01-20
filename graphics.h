#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "game.h"
#include "snake.h"
#include <SDL2/SDL.h>

/* Initialize SDL and create a window */
int initGraphics(int width, int height);

/* Draw the current state of the board and snakes */
void drawBoard(Board *b, Snake *s1, Snake *s2, int twoPlayer);

/* Close SDL and cleanup */
void closeGraphics();

#endif
