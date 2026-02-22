/*
File Name: T_RENDER.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifying the render implementation

============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_render
4. To run, type t_render.tos
5. Press any key to switch to next render
7. Type: Rm *.o *.tos, to remove all files before compiling again.
*/

#include <stdio.h>
#include <osbind.h>
#include "MODEL.H"
#include "RENDER.H"
#include "raster.h"

/*initialize the board with standard layout*/
void initial_data(Model *model);

void disable_cursor();


void initial_data(Model *model) {
    int i;

    model->balls_remaining = 3;
    model->score.value = 0;
    model->game_over = 0;

    /*inital ball starting position*/
    model->ball.x = 300;
    model->ball.y = 340;

    /*left paddle*/
    model->paddles[0].x = 260;
    model->paddles[0].y = 350;
    model->paddles[0].current_slant = 0;
    model->paddles[0].is_rising = 0;

    /*right paddle*/
    model->paddles[1].x = 340;
    model->paddles[1].y = 350;
    model->paddles[1].current_slant = 0;
    model->paddles[1].is_rising = 0;

    for (i = 0; i < 2; i++) {
        model->paddles[i].current_slant = 0;
        model->paddles[i].is_rising = 0;
    }

    /* bumper with 25 points */
    model->bumpers[0].x = 220;
    model->bumpers[0].y = 200;
    model->bumpers[0].value = 25;

    /* bumper with 50 points */
    model->bumpers[1].x = 380;
    model->bumpers[1].y = 200;
    model->bumpers[1].value = 50;

    /* bumper with 100 points */
    model->bumpers[2].x = 300;
    model->bumpers[2].y = 100;
    model->bumpers[2].value = 100;

    /* wall positions */
    /* top wall */
    model->walls[0].x = 0;
    model->walls[0].y = 0;
    model->walls[0].width = 640;
    model->walls[0].height = 10;

    /* left wall */
    model->walls[1].x = 150;
    model->walls[1].y = 0;
    model->walls[1].width = 10;
    model->walls[1].height = 400;

    /* right wall */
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


}


int main() {
    Model model;
    UINT32 *base32 = (UINT32 *)Physbase();

    initial_data(&model);

    disable_cursor();
    render_model(&model, base32);
    disable_cursor();
    Cnecin();
    clear_screen(base32);

    model.paddles[0].current_slant = 2;
    model.paddles[1].current_slant = 2;
    model.bumpers[0].is_lit = 1;
    model.bumpers[1].is_lit = 1;
    model.bumpers[2].is_lit = 1;
    model.ball.x = 300;
    model.ball.y = 140;

    render_model(&model, base32);
    disable_cursor();
    Cnecin();
    clear_screen(base32);

    return 0;
}


void disable_cursor()
{
    printf("\033f");
    fflush(stdout);
}