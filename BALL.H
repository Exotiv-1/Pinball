#ifndef BALL_H
#define BALL_H

#include "TYPES.H"

#define BALL_WIDTH  8
#define BALL_HEIGHT 8

typedef struct {
    UINT16 x; /* current x postion */
    UINT16 y; /* current y postion */
    int vx; /* horizontal velocity */
    int vy; /* vertical velocity */
} Ball;

/* updates the ball's position based on its current velocity */
void move_ball(Ball *ball);

/* applies gravity to the ball's vertical velocity and caps the maximum velocity to 8*/
void apply_gravity(Ball *ball);

#endif