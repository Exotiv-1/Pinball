/*
File Name: PINBALL.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the main game module, containing the inital game state, the clock timer, and 
the main game loop.

*/

#include <osbind.h>
#include "TYPES.H"
#include "MODEL.H"
#include "EVENTS.H"
#include "RENDER.H"
#include "raster.h"
#include "INPUT.H"


/* 
gets the current time from the Atari's built-in 70hz clock 
Returns the current timer value as a UINT32
*/
UINT32 get_time();

UINT32 get_time() {
    long *timer = (long *)0x462;
    UINT32 timeNow;
    long old_spp;

    old_spp = Super(0);  /* enter privileged mode*/
    timeNow = (UINT32)*timer;
    Super(old_spp);  /* exit privileged mode asap */

    return timeNow;
}


int main() {
    Model old_model, new_model;
    UINT32 *base32 = (UINT32 *)Physbase();
    UINT32 timeThen, timeNow, timeElapsed;
    int quit;

    /* initalize tthe model */
    init_model(&new_model);
    old_model = new_model; /* save inital state */

    render_background(&new_model, base32); /* renders the walls are score text */
    render_model(&old_model, &new_model, base32); /* renders the inital positions*/

    quit = 0; /* sets quit = false*/

    timeThen = get_time(); /* inital time */

    while (!quit) {

        if (has_input()) {
            char key = get_input();

            if (key == 'a' || key == 'A') {
                request_left_paddle_up(&new_model);
                if (key == 'd' || key == 'D') {
                    request_right_paddle_up(&new_model);
                }
            } else if (key == 'd' || key == 'D') {
                request_right_paddle_up(&new_model);
                if (key == 'a' || key == 'A') {
                    request_left_paddle_up(&new_model);
                }
            } else if (key == ' ') { /* Space bar */
                request_launch_ball(&new_model);
            } else if (key == 27) { /* Esc key */
                request_quit(&new_model); /* sets the game_over to 2*/
            } else {
                request_left_paddle_down(&new_model);
                request_right_paddle_down(&new_model);
            }

            /*TODO: FIX THE PADDLE SLANT NOT GOING DOWN WHEN KEY RELEASED*/
        }

        timeNow = get_time();
        timeElapsed = timeNow - timeThen;

        /* check if the clock ticked */
        if (timeElapsed > 0) {

            old_model = new_model; /* save the previous state before changing */

            process_synch_events(&new_model);

            process_cond_events(&new_model);

            render_model(&old_model, &new_model, base32);

            timeThen = timeNow;
        }

        if (new_model.game_over == 1 || new_model.game_over == 2) {
            quit = 1;
        }

    }



    return 0;
}