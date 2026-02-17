/*
File Name: BALL.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Ball structure and declares the functions for the
ball's movement and gravity

*/

#ifndef BALL_H
#define BALL_H

#include "TYPES.H"

#define BALL_WIDTH  8
#define BALL_HEIGHT 8

typedef struct {
    UINT16 x; /* current x postion */
    UINT16 y; /* current y postion */
    int vx; /* horizontal velocity (pixels per update)*/
    int vy; /* vertical velocity (pixels per update)*/
} Ball;

/* updates the ball's position based on its current velocity */
void move_ball(Ball *ball);

/* applies gravity to the ball's vertical velocity and caps the maximum velocity to 8*/
void apply_gravity(Ball *ball);

#endif