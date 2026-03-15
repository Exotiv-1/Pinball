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
    model->score.value = 0;
    model->game_over = 0;

    /*ball initial starting position */
    model->ball.x = 472;
    model->ball.y = 330;
    model->ball.vx = 0;
    model->ball.vy = 0;

    /*left paddle (right edge is at 293)*/
    model->paddles[0].x = 261;
    model->paddles[0].y = 350;
    model->paddles[0].current_slant = 0;
    model->paddles[0].is_rising = 0;

    /*right paddle (left edge is at 317, this gives a 24 pixel gap)*/
    model->paddles[1].x = 317;
    model->paddles[1].y = 350;
    model->paddles[1].current_slant = 0;
    model->paddles[1].is_rising = 0;

    /* wall positions */
    /* top wall */
    model->walls[0].x = 0;
    model->walls[0].y = 0;
    model->walls[0].width = 640;
    model->walls[0].height = 10;

    /* left wall (the playable area starts at 160)*/
    model->walls[1].x = 150;
    model->walls[1].y = 0;
    model->walls[1].width = 10;
    model->walls[1].height = 400;

    /* right wall (the playable area ends at 450)*/
    model->walls[2].x = 450;
    model->walls[2].y = 30;
    model->walls[2].width = 10;
    model->walls[2].height = 400;

    /* launch lane left wall */
    model->walls[3].x = 460;
    model->walls[3].y = 30;
    model->walls[3].width = 10;
    model->walls[3].height = 400;

    /* launch lane right wall */
    model->walls[4].x = 490;
    model->walls[4].y = 0;
    model->walls[4].width = 10;
    model->walls[4].height = 400;

    /*horizontal wall to the left of the left paddle */
    model->walls[5].x = 160;
    model->walls[5].y = 350;
    model->walls[5].width = 101;
    model->walls[5].height = 16;

    /*horizontal wall to the right of the right paddle*/
    model->walls[6].x = 349;
    model->walls[6].y = 350;
    model->walls[6].width = 101;
    model->walls[6].height = 16;

    /*rebound zone, top right corner of launch lane */
    model->walls[7].x = 470;
    model->walls[7].y = 10;
    model->walls[7].width = 20;
    model->walls[7].height = 15;

    /* bumper with 25 points */
    model->bumpers[0].x = 209;
    model->bumpers[0].y = 200;
    model->bumpers[0].value = 25;
    model->bumpers[0].is_lit = 0;
    model->bumpers[0].flash_timer = 0;

    /* bumper with 50 points */
    model->bumpers[1].x = 369;
    model->bumpers[1].y = 200;
    model->bumpers[1].value = 50;
    model->bumpers[1].is_lit = 0;
    model->bumpers[1].flash_timer = 0;

    /* bumper with 100 points */
    model->bumpers[2].x = 289;
    model->bumpers[2].y = 100;
    model->bumpers[2].value = 100;
    model->bumpers[2].is_lit = 0;
    model->bumpers[2].flash_timer = 0;


}