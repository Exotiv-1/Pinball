/*
File Name: MODEL.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the initialization logic for the model.
Sets the starting positions, sizes, and states for all game objects.

*/

#include "MODEL.H"

void init_model(Model *model) {

    score_reset(&model->score);
    model->balls_remaining = 3;
    model->game_over = 0;

    /*ball initial starting position */
    model->ball.x = 615;
    model->ball.y = 300;
    model->ball.vx = 0;
    model->ball.vy = 0;

    /*left paddle*/
    model->paddles[0].x = 280;
    model->paddles[0].y = 350;
    model->paddles[0].current_slant = 0;
    model->paddles[0].is_rising = 0;

    /*right paddle*/
    model->paddles[1].x = 320;
    model->paddles[1].y = 350;
    model->paddles[1].current_slant = 0;
    model->paddles[1].is_rising = 0;

    /* wall positions */
    /* top wall */
    model->walls[0].x = 0;
    model->walls[0].y = 0;
    model->walls[0].width = 640;
    model->walls[0].height = 10;

    /* left wall */
    model->walls[1].x = 0;
    model->walls[1].y = 0;
    model->walls[1].width = 10;
    model->walls[1].height = 400;

    /* right wall */
    model->walls[2].x = 590;
    model->walls[2].y = 0;
    model->walls[2].width = 10;
    model->walls[2].height = 400;

    /* launch lane left wall */
    model->walls[3].x = 600;
    model->walls[3].y = 0;
    model->walls[3].width = 10;
    model->walls[3].height = 400;

    /* launch lane right wall */
    model->walls[4].x = 630;
    model->walls[4].y = 0;
    model->walls[4].width = 10;
    model->walls[4].height = 400;

    /* bumper with 25 points */
    model->bumpers[0].x = 250;
    model->bumpers[0].y = 200;
    model->bumpers[0].value = 25;

    /* bumper with 50 points */
    model->bumpers[1].x = 350;
    model->bumpers[1].y = 200;
    model->bumpers[1].value = 50;

    /* bumper with 100 points */
    model->bumpers[2].x = 300;
    model->bumpers[2].y = 100;
    model->bumpers[2].value = 100;

}