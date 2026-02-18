/*
File Name: BUMPER.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the logic for setting the is_lit flag

*/

#include "BUMPER.H"


void update_bumper_flash(Bumper *bumper) {
    bumper->flash_timer++;

    /* toggles every 5 ticks */
    if (bumper->flash_timer > 5) {
        if (bumper->is_lit == 1) {
            bumper->is_lit = 0;     /*switch to dark*/
        } else {
            bumper->is_lit = 1;     /*switch to ight*/
        }
        bumper->flash_timer = 0;
    }
}