/*
File Name: RENDER.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the functions for every object to appear on the screen
 
*/

#include "RENDER.H"
#include "raster.h"
#include "BITMAPS.H"
#include <stdio.h>



void render_ball(const Ball *ball, UINT16 *base16) {
    plot_16bit_bitmap(base16, ball->y, ball->x, BALL16_BITMAP, BALL_HEIGHT);
}

void render_left_paddle(const Paddle *paddle, UINT32 *base32) {
    const UINT32 *bitmap;
    int render_y = paddle->y; /*shifts the bitmap up based on the slant so it is aligned with wall*/

    if (paddle->current_slant == 0) {
        bitmap = LPD_BITMAP;
        render_y -= 8;
    } else if (paddle->current_slant == 1) {
        bitmap = LPF_BITMAP;
        render_y -= 11;
    } else {
        bitmap = LPU_BITMAP;
        render_y -= 18;
    }

    plot_32bit_bitmap(base32, render_y, paddle->x, bitmap, 32);
}

void render_right_paddle(const Paddle *paddle, UINT32 *base32) {
    const UINT32 *bitmap;
    int render_y = paddle->y; /*shifts the bitmap up based on the slant so it is aligned with wall*/

    if (paddle->current_slant == 0) {
        bitmap = RPD_BITMAP;
        render_y -= 8;
    } else if (paddle->current_slant == 1) {
        bitmap = RPF_BITMAP;
        render_y -= 11;
    } else {
        bitmap = RPU_BITMAP;
        render_y -= 18;
    }

    plot_32bit_bitmap(base32, render_y, paddle->x, bitmap, 32);
}

void render_bumper(const Bumper *bumper, UINT32 *base32, int is_lit) {
    const UINT32 *bitmap;

    if (bumper->value == 25) {
        if (is_lit == 1) {
            bitmap = WB25_BITMAP;
        } else {
            bitmap = BLB25_BITMAP;
        }
    } else if (bumper->value == 50) {
        if (is_lit  == 1) {
            bitmap = WB50_BITMAP;
        } else {
            bitmap = BLB50_BITMAP;
        }
    } else {
        if (is_lit == 1) {
            bitmap = WB100_BITMAP;
        } else {
            bitmap = BLB100_BITMAP;
        }
    }

    plot_32bit_bitmap(base32, bumper->y, bumper->x, bitmap, BUMPER_HEIGHT);
}

void render_wall(const Wall *wall, UINT32 *base32) {

    /* draws the triangle in the top right of launch lane (wall 7)*/
    if (wall->x == 470 && wall->y == 10) {
        plot_triangle(base32, wall->y, wall->x + wall->width - 1, wall->width, wall->height, 3);

    } else {
        /* draw normal walls */
        plot_rectangle(base32, wall->y, wall->x, wall->height, wall->width);
    }

}

void render_score(UINT32 current_score, UINT8 *base8) {
    char score_text[10];

    sprintf(score_text, "%06lu", current_score); /*converts integer score to 6 digit string*/

    plot_string(base8, 10, 66, score_text);
    
}

void render_balls_remaining(UINT16 balls_remaining, UINT8 *base8) {
    char balls_text[3];

    sprintf(balls_text, "%02u", balls_remaining); 

    plot_string(base8, 40, 133, balls_text);

}



void render_background(const Model *model, UINT32 *base32) {
    int i;
    UINT8 *base8 = (UINT8 *)base32;

    clear_screen(base32);

    for (i = 0; i < NUM_WALLS; i++) {
        render_wall(&model->walls[i], base32);
    }

    plot_string(base8, 10, 10, "SCORE:");
    plot_string(base8, 40, 5, "BALLS REMAINING:");

    plot_string(base8, 260, 5, "CONTROLS:");
    plot_string(base8, 280, 5, "A: LEFT PADDLE UP");
    plot_string(base8, 300, 5, "D: RIGHT PADDLE UP");
    plot_string(base8, 320, 5, "SPACE: LAUNCH BALL");
    plot_string(base8, 340, 5, "ESC: QUIT");

}


void render_model(const Model *old_model, const Model *new_model, UINT32 *base32) {
    int i;
    UINT16 *base16 = (UINT16 *)base32;
    UINT8 *base8 = (UINT8 *)base32;

    /* clear all old positions of paddle, ball, bumpers, and score */
    if (old_model->balls_remaining > 0) {
        clear_region(base32, old_model->ball.y, old_model->ball.x, BALL_HEIGHT, BALL_WIDTH);
    }

    /*the paddle slants shift up the bitmap up to 18 pixels higher, so erase the whole thing starting from y - 18 */
    clear_region(base32, old_model->paddles[0].y - 18, old_model->paddles[0].x, 42, 32);
    clear_region(base32, old_model->paddles[1].y - 18, old_model->paddles[1].x, 42, 32);

    /* clear old bumpers */
    for (i = 0; i < NUM_BUMPERS; i++) {
        clear_region(base32, old_model->bumpers[i].y, old_model->bumpers[i].x, BUMPER_HEIGHT, BUMPER_WIDTH);
    }

    /* clear old score numbers */
    clear_region(base32, 10, 66, 8, 48);
    clear_region(base32, 40, 133, 8, 16); /* clear balls remaining number */


    /* render all the new positions*/
    /* renders the floors again since a chunk gets cleared when changing paddle slants */
    render_wall(&new_model->walls[5], base32);
    render_wall(&new_model->walls[6], base32);

    for (i = 0; i < NUM_BUMPERS; i++) {
        render_bumper(&new_model->bumpers[i], base32, new_model->bumpers[i].is_lit);
    }

    render_left_paddle(&new_model->paddles[0], base32);
    render_right_paddle(&new_model->paddles[1], base32);

    if (new_model->balls_remaining > 0) {
        render_ball(&new_model->ball, base16);
    }

    render_score(new_model->score.value, base8);
    render_balls_remaining(new_model->balls_remaining, base8);

}
