/*
File Name: ASYNCH.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements async event functions triggered by user input
*/

#include "ASYNCH.H"


void request_left_paddle_up(Model *model) {
    model->paddles[0].is_rising = 1;
}

void request_left_paddle_down(Model *model) {
    model->paddles[0].is_rising = 0;
}

void request_right_paddle_up(Model *model) {
    model->paddles[1].is_rising = 1;
}

void request_right_paddle_down(Model *model) {
    model->paddles[1].is_rising = 0;
}

void request_launch_ball(Model *model) {
    if (model->ball.x == 472 && model->ball.y == 330 && model->ball.vx == 0 && model->ball.vy == 0 && model->balls_remaining > 0) {
        model->ball.vy = -30;
        model->ball.vx = -0;
    }
}

void request_quit(Model *model) {
    model->game_over = 2; /* quits the whole game */
}