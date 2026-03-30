/*
File Name: PINBALL.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the main game module, containing the inital game state, the clock timer, and 
the main game loop.

*/

#include <stdio.h>
#include <osbind.h>
#include "TYPES.H"
#include "MODEL.H"
#include "EVENTS.H"
#include "RENDER.H"
#include "raster.h"
#include "INPUT.H"
#include "MUSIC.H"
#include "PSG.H"
#include "SPLASH.H"

/* worst case: 255 byte shift is needed. Adding extra 255 byte wiggle room accounts for the shift */
static UINT8 buffer[32255];


UINT32 get_time();
UINT32 *get_aligned_buffer(UINT8 *buffer);
void process_keyboard_input(Model *model);
void run_game(UINT32 *original_buffer);


/*
Processess all asynch keyboard inputs from the user
*/
void process_keyboard_input(Model *model) {
    char key;

    if (has_input()) {
        key = get_input();

        if (key == 'a' || key == 'A') {
            request_left_paddle_up(model);
            if (key == 'd' || key == 'D') {    /* allows both paddles to rise */
                request_right_paddle_up(model);
            }
        } else if (key == 'd' || key == 'D') {
            request_right_paddle_up(model);
            if (key == 'a' || key == 'A') {    /* allows both paddles to rise */
                request_left_paddle_up(model);
            }
        } else if (key == ' ') { /* Space bar */
            request_launch_ball(model);
        } else if (key == 27) { /* Esc key */
            request_quit(model); /* sets the game_over to 2*/
        } else {
            request_left_paddle_down(model);
            request_right_paddle_down(model);
        }

        /*TODO: FIX THE PADDLE SLANT NOT GOING DOWN WHEN KEY RELEASED*/
    }

}

/*
Returns a 256-byte aligned UINT32 pointer in the given array.

Parameters:
    buffer - pointer to the start of the byte array

Returns:
    a UINT32 pointer to the first 256-byte aligned address in the buffer
*/
UINT32 *get_aligned_buffer(UINT8 *buffer) {
    UINT32 address = (UINT32)buffer;

    if (address %  256 != 0) {
        address += 256 - (address % 256);
    }

    return (UINT32 *)address;
}

/* 
gets the current time from the Atari's built-in 70hz clock 
    
Returns: 
    the current timer value as a UINT32
*/
UINT32 get_time() {
    long *timer = (long *)0x462;
    UINT32 timeNow;
    long old_spp;

    old_spp = Super(0);  /* enter privileged mode*/
    timeNow = (UINT32)*timer;
    Super(old_spp);  /* exit privileged mode asap */

    return timeNow;
}


/* 
The main game loop. Handles double buffering, event processing, 
rendering, and music

Input:
    original_buffer(UINT32*): pointer to the inital frame buffer to restore at exit.
    
*/
void run_game(UINT32 *original_buffer) {

    /* each buffer needs its own snapshot of the model. They need what was last drawn on it */
    Model snapshot1; /* paired with front buffer */
    Model snapshot2; /* paired with the back buffer */

    UINT32 *front_buffer;     /* the buffer currently being displayed */
    UINT32 *back_buffer;      /* the buffer currently being render to */
    UINT32 *swap_buffer;      /* used for swaping buffers */

    Model *front_buffer_snap;  /* points to the snapshot paired with the front buffer */
    Model *back_buffer_snap;   /* points to the snapshot paired with the back buffer */
    Model *swap_buffer_snap;   /* holds one snapshot during the swap */

    Model model;
    UINT32 timeThen, timeNow, timeElapsed;
    int quit;

    /* initalize buffer */
    front_buffer = original_buffer;
    back_buffer = get_aligned_buffer(buffer);

    /* initalize the model and snapshots */
    init_model(&model);
    snapshot1 = model;
    snapshot2 = model;
    front_buffer_snap = &snapshot1;
    back_buffer_snap = &snapshot2;

    /* both buffers need the background drawn before flipping */
    render_background(&model, front_buffer); /* renders the walls are score text */
    render_model(front_buffer_snap, &model, front_buffer); /* renders the inital positions*/
    *front_buffer_snap = model;

    render_background(&model, back_buffer); 
    render_model(back_buffer_snap, &model, back_buffer); 
    *back_buffer_snap = model;

    quit = 0; /* sets quit = false*/

    start_music();
    timeThen = get_time(); /* inital time */

    /* main game loop */
    while (!quit) {

        process_keyboard_input(&model);

        timeNow = get_time();
        timeElapsed = timeNow - timeThen;

        /* check if the clock ticked */
        if (timeElapsed > 0) {

            process_synch_events(&model);
            process_cond_events(&model);

            render_model(back_buffer_snap, &model, back_buffer);
            *back_buffer_snap = model;

            Setscreen(-1, back_buffer, -1);
            Vsync();

            /* swap buffers */
            swap_buffer = front_buffer;
            front_buffer = back_buffer;
            back_buffer = swap_buffer;

            /* swap snapshots so they are paired with the correct buffer */
            swap_buffer_snap = front_buffer_snap;
            front_buffer_snap = back_buffer_snap;
            back_buffer_snap = swap_buffer_snap;

            update_music(timeElapsed);
            timeThen = timeNow;
        }

        if (model.game_over == 1 || model.game_over == 2) {
            quit = 1;
        }
    }
}


int main() {
    UINT32 *original_buffer;  /* original frame buffer that gets restored on quit */
   

    disable_cursor(); /* hides blinking cursor */
    original_buffer = (UINT32 *)Physbase();
    
    /* splash screen first */
    if (show_splash_screen() == 1) {

        run_game(original_buffer);
    }

    /* restore the original buffer */
    Setscreen(-1, original_buffer, -1);
    clear_screen(original_buffer);
    stop_sound();
    return 0;
}


void disable_cursor()
{
    printf("\033f");
    fflush(stdout);
}