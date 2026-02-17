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
        bumper->is_lit = !bumper->is_lit;
        bumper->flash_timer = 0;
    }
}