/*
File Name: BALL.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the physics logic for the ball

*/

#include "BALL.H"

void move_ball(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;
}

void apply_gravity(Ball *ball) {
    ball->vy += 1;

    if (ball->vy > 8) {
        ball->vy = 8;
    }
}
