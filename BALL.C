#include "BALL.H"

void move_ball(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;
}

void apply_gravity(Ball *ball) {
    ball->y += 1;

    if (ball->vy > 8) {
        ball->vy = 8;
    }
}
