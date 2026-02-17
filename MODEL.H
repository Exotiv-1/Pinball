#ifndef MODEL_H
#define MODEL_H

#include "TYPES.H"
#include "BALL.H"
#include "BUMPER.H"
#include "PADDLE.H"
#include "WALL.H"
#include "SCORE.H"

#define NUM_BUMPERS 3
#define NUM_WALLS   3

typedef struct {
    Ball Ball;
    Paddle paddles[2];  /* 0 is left paddle, 1 is right paddle */
    Bumper bumpers[NUM_BUMPERS]; /* 0 = 25 point bumper, 1 = 50 point bumper, 2 = 100 point bumper*/
    Wall walls[NUM_WALLS];
    Score score;
    int balls_remaining;
    int game_over;
} Model;

void init_model(Model *model);


#endif
