/*
File Name: SYNCH.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the synch event handlers
*/

#include "SYNCH.H"
#include "BALL.H"
#include "PADDLE.H"
#include "BUMPER.H"
#include "SCORE.H"

void process_synch_events(Model *model) {
    int i;

    update_paddle_slant(&model->paddles[0]);
    update_paddle_slant(&model->paddles[1]);

    for (i = 0; i < NUM_BUMPERS; i++) {
        update_bumper_flash(&model->bumpers[i]);
    }

    update_score_display(&model->score);

    /* applies gravity only when the ball is not in launch state*/
    if (model->ball.x == 472 && model->ball.y == 330 && model->ball.vx == 0 && model->ball.vy == 0) {
        /* do nothing, waiting for the launch ball key*/
    } else {

        move_ball(&model->ball);
        apply_gravity(&model->ball);
    }

    /*TEMP: FORCES THE PADDLE SLANT TO GO DOWN, CHANGE IN LATER CHECKPOINT
    model->paddles[0].is_rising = 0;
    model->paddles[1].is_rising = 0;
     */


}