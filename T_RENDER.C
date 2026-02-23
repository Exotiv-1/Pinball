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

void disable_cursor();

int main() {
    Model model;
    UINT32 *base32 = (UINT32 *)Physbase();

    init_model(&model);

    disable_cursor();
    render_model(&model, base32);
    disable_cursor();
    Cnecin();
    clear_screen(base32);

    model.score.value = 100;
    model.paddles[0].current_slant = 1;
    model.paddles[1].current_slant = 1;
    model.bumpers[0].is_lit = 1;
    model.bumpers[1].is_lit = 1;
    model.bumpers[2].is_lit = 1;
    model.ball.x = 300;
    model.ball.y = 140;

    render_model(&model, base32);
    disable_cursor();
    Cnecin();
    clear_screen(base32);

    score_add(&model.score, 10000000);
    model.paddles[0].current_slant = 2;
    model.paddles[1].current_slant = 2;
    model.bumpers[0].is_lit = 0;
    model.bumpers[1].is_lit = 0;
    model.bumpers[2].is_lit = 0;
    model.ball.x = 400;
    model.ball.y = 100;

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