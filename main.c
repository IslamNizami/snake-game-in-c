#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"
#include "game.h"
#include "scores.h"
#include "graphics.h"
#include <SDL2/SDL.h>

/* Controls:
   Player 1: arrow keys
   Player 2: W,A,S,D
*/

int main(int argc, char* argv[]){
    
    srand((unsigned int)time(NULL));

    //Promt user for game mode
    int modeChoice = 0;
    printf("Select Mode:\n");
    printf("1. Single Player\n");
    printf("2. Two Player\n");
    printf("Enter choice: ");
    scanf("%d",&modeChoice);

    int twoPlayer = 0;
    if(modeChoice == 2){
        twoPlayer = 1;
    }

    int width = 30;
    int height = 20;

    if(initGraphics(width,height) != 0){
        fprintf(stderr,"Failed to init SDL\n");
        return 1;
    }

    Board* board = createBoard(width,height);
    Snake* s1 = createSnake(width/4, height/2);
    Snake* s2 = NULL;

    if(twoPlayer){
        s2 = createSnake(3*width/4, height/2);
    }

    int running = 1;
    Uint32 lastMove = SDL_GetTicks();
    int delay = 150; // ms per move;

    //Track apple position
    int appleX, appleY;
    //Place initial apple once at start;
    placeApple(board,&appleX,&appleY);

    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_QUIT){
                running = 0;
                break;
            }
            else if(e.type == SDL_KEYDOWN){
                if(e.key.keysym.sym == SDLK_ESCAPE){
                    running = 0;
                }
                else if (e.key.keysym.sym == SDLK_UP){
                    setSnakeDirection(s1,0,-1);
                }
                else if (e.key.keysym.sym == SDLK_DOWN){
                    setSnakeDirection(s1,0,1);
                }
                else if(e.key.keysym.sym == SDLK_LEFT){
                    setSnakeDirection(s1,-1,0);
                }
                else if(e.key.keysym.sym == SDLK_RIGHT){
                    setSnakeDirection(s1,1,0);
                }

                if(twoPlayer && s2){
                    if(e.key.keysym.sym==SDLK_w) setSnakeDirection(s2,0,-1);
                    else if(e.key.keysym.sym==SDLK_s) setSnakeDirection(s2,0,1);
                    else if(e.key.keysym.sym==SDLK_a) setSnakeDirection(s2,-1,0);
                    else if(e.key.keysym.sym==SDLK_d) setSnakeDirection(s2,1,0);
                }
            }
        }

        Uint32 now = SDL_GetTicks();
        if(now - lastMove > (Uint32)delay){
            int grow1 = checkAppleEaten(board,s1);
            moveSnake(s1,grow1);

            int grow2 = 0;
            if(twoPlayer && s2){
                grow2 = checkAppleEaten(board,s2);
                moveSnake(s2,grow2);
            }

            //Clear and replace snakes;
            clearBoard(board);
            placeSnakes(board,s1,s2,twoPlayer);

            if(grow1 || grow2){
                //if apple was eaten by any snake, place a new one
                placeApple(board,&appleX,&appleY);
            }else{
                //Apple not eaten restore it to the same position
                board->cells[appleY][appleX] = CELL_APPLE; 
            }

            //Check collisions
            if(checkCollision(board,s1,s2,twoPlayer)){
                updateScores(s1->score);
                running = 0;
            }
            if(twoPlayer && s2 && checkCollision(board,s2,s1,twoPlayer)){
                updateScores(s2->score);
                running = 0;
            }

            drawBoard(board,s1,s2,twoPlayer);
            lastMove = now;
        }
        SDL_Delay(10);
    }

    freeSnake(s1);
    if(s2){
        freeSnake(s2);
    }
    freeBoard(board);
    closeGraphics();

    return 0;
}