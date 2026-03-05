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
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <stdio.h>
#include <osbind.h>
#include "MODEL.H"
#include "RENDER.H"
#include "raster.h"

void disable_cursor();

int main() {
    Model old_model, new_model;
    UINT32 *base32 = (UINT32 *)Physbase();

    init_model(&new_model);
    old_model = new_model; /* save inital state */

    disable_cursor();
    render_background(&new_model, base32); /* renders the walls are score text */
    render_model(&old_model, &new_model, base32); /* renders the inital positions*/
    Cnecin();

    old_model = new_model; /* save the previous state before changing */

    new_model.score.value = 100;
    new_model.paddles[0].current_slant = 1;
    new_model.paddles[1].current_slant = 1;
    new_model.bumpers[0].is_lit = 1;
    new_model.bumpers[1].is_lit = 1;
    new_model.bumpers[2].is_lit = 1;
    new_model.ball.x = 160;
    new_model.ball.y = 140;

    render_model(&old_model, &new_model, base32);
    Cnecin();

    old_model = new_model; /* save the previous state before changing */

    score_add(&new_model.score, 10000000);
    new_model.paddles[0].current_slant = 2;
    new_model.paddles[1].current_slant = 2;
    new_model.bumpers[0].is_lit = 0;
    new_model.bumpers[1].is_lit = 0;
    new_model.bumpers[2].is_lit = 0;
    new_model.ball.x = 400;
    new_model.ball.y = 100;

    render_model(&old_model, &new_model, base32);
    Cnecin();
    clear_screen(base32);

    return 0;
}


void disable_cursor()
{
    printf("\033f");
    fflush(stdout);
}