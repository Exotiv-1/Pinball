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
    plot_bitmap_16(base16, ball->y, ball->x, BALL16_BITMAP, BALL_HEIGHT);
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

    plot_bitmap_32(base32, render_y, paddle->x, bitmap, 32);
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

    plot_bitmap_32(base32, render_y, paddle->x, bitmap, 32);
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

    plot_bitmap_32(base32, bumper->y, bumper->x, bitmap, BUMPER_HEIGHT);
}

void render_wall(const Wall *wall, UINT32 *base32) {
    plot_rectangle(base32, wall->y, wall->x, wall->height, wall->width);
}

void render_score(UINT32 current_score, UINT8 *base8) {
    char score_text[10];

    sprintf(score_text, "%06lu", current_score); /*converts integer score to 6 digit string*/

    plot_string(base8, 10, 10, "SCORE:");

    plot_string(base8, 10, 66, score_text);
    
}


void render_model(const Model *model, UINT32 *base32) {
    int i;
    UINT16 *base16 = (UINT16 *)base32;
    UINT8 *base8 = (UINT8 *)base32;

    clear_screen(base32);

    for (i = 0; i < NUM_WALLS; i++) {
        render_wall(&model->walls[i], base32);
    }

    for (i = 0; i < NUM_BUMPERS; i++) {
        render_bumper(&model->bumpers[i], base32, model->bumpers[i].is_lit);
    }

    render_left_paddle(&model->paddles[0], base32);
    render_right_paddle(&model->paddles[1], base32);

    if (model->balls_remaining > 0) {
        render_ball(&model->ball, base16);
    }

    render_score(model->score.value, base8);

}
