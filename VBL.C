/*
File Name: VBL.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the functions for the VBL ISR 

*/

#include "VBL.H"
#include "EVENTS.H"
#include "MUSIC.H"
#include "PSG.H"
#include <osbind.h>

typedef void (*Vector)();
void vbl_isr(); /* assembly ISR label */

static Vector saved_vbl_vector = (Vector)0;   /* saves original VBL ISR so it can be restored later */
static volatile int render_request = 0;
static Model *game_model = 0;       /* pointer to game model, set by instal_vbl*/


/* replaces TOS ISR with a custom ISR */
static Vector install_vector(int num, Vector new_vector) {
    Vector orig;
    Vector *vectp = (Vector *)((long)num << 2);
    long old_ssp = Super(0);
    orig = *vectp;
    *vectp = new_vector;

    Super(old_ssp);
    return orig;
}

/* 
called from the VBL assembly ISR wrapper

updates music, processes synch and cond events, then sets render request flag
*/
void vbl_handler() {
    if (game_model == 0) {
        return;
    }
    psg_enter_isr_mode();
    update_music(1);

    /* only advances the model if the main loop has used the last render request. This helps keep the buffer snapshots in sync */
    if (render_request == 0) {
        process_synch_events(game_model);
        process_cond_events(game_model);
        render_request = 1;
    }
    psg_exit_isr_mode();

}

/* 
installs custom VBL ISR 

Parameters:
    model - pointer to the game model

*/
void install_vbl(Model *model) {
    game_model = model;
    saved_vbl_vector = install_vector(VBL_VECTOR_NUM, vbl_isr);

}

/* restores the original VBL ISR when the program is done using the custom VBL ISR */
void restore_vbl() {
    install_vector(VBL_VECTOR_NUM, saved_vbl_vector);
    game_model = 0;
}


/* returns 1 if the VBL ISR has signalled that a new frame should be rendered, 0 otherwise */
int get_render_request() {
    return render_request;
}

/* clears the render request flag after the main loop has rendered a frame*/
void clear_render_request() {
    render_request = 0;
}


