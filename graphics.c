#include <SDL2/SDL.h>
#include "graphics.h"

/* Simple pixel scale */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static int cellSize = 20;

int initGraphics(int width, int height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL_Init Error: %s\n", SDL_GetError());
        return -1;
    }

    window = SDL_CreateWindow("Snake Game",
                               SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED,
                               width * cellSize,
                               height * cellSize,
                            SDL_WINDOW_SHOWN | SDL_WINDOW_INPUT_FOCUS);
    if (!window) {
        SDL_Log("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_RaiseWindow(window);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    return 0;
}

void drawBoard(Board* b, Snake* s1, Snake* s2, int twoPlayer) {
    // 1️⃣ Clear background (black)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // 2️⃣ Draw the board apples
    for (int y = 0; y < b->height; y++) {
        for (int x = 0; x < b->width; x++) {
            if (b->cells[y][x] == CELL_APPLE) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Red apple
                SDL_Rect rect = { x * cellSize, y * cellSize, cellSize, cellSize };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }

    // 3️⃣ Draw first snake in GREEN
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Green
    for (SnakeSegment* seg = s1->head; seg != NULL; seg = seg->next) {
        SDL_Rect rect = { seg->x * cellSize, seg->y * cellSize, cellSize, cellSize };
        SDL_RenderFillRect(renderer, &rect);
    }

    // 4️⃣ Draw second snake in BLUE if twoPlayer
    if (twoPlayer && s2) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue
        for (SnakeSegment* seg = s2->head; seg != NULL; seg = seg->next) {
            SDL_Rect rect = { seg->x * cellSize, seg->y * cellSize, cellSize, cellSize };
            SDL_RenderFillRect(renderer, &rect);
        }
    }

    // 5️⃣ Present everything on screen
    SDL_RenderPresent(renderer);
}


void closeGraphics() {
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = NULL;
    }
    SDL_Quit();
}
