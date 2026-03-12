/*
File Name: MODEL.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Model structure

*/

#ifndef MODEL_H
#define MODEL_H

#include "TYPES.H"
#include "BALL.H"
#include "BUMPER.H"
#include "PADDLE.H"
#include "WALL.H"
#include "SCORE.H"

#define NUM_BUMPERS 3
#define NUM_WALLS   8

typedef struct {
    Ball ball;
    Paddle paddles[2];  /* 0 is left paddle, 1 is right paddle */
    Bumper bumpers[NUM_BUMPERS]; /* 0 = 25 point bumper, 1 = 50 point bumper, 2 = 100 point bumper*/
    Wall walls[NUM_WALLS]; /*0 = top wall, 1 = left wall, 2 = right wall, 3 = launch lane left wall, 
                            4 = launch lane right wall*, 5 = horizontal wall to the left of the left paddle, 6 = horizontal wall to the right of the right paddle 
                            7 = a rebound zone in the top right corner of launch lane (visually triangle shape)*/
    Score score;
    int balls_remaining;
    int game_over;  /* 2 is quit the game, 1 is out of balls, 0 is just normal gameplay */
} Model;

/* initializes all objects in the model to their starting positions */
void init_model(Model *model);


#endif
