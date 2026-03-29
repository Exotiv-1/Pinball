/*
File Name: T_MUSIC.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifing the music module implementation.
============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_music
4. To run, type t_music.tos
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <osbind.h>
#include <stdio.h>
#include "PSG.H"
#include "MUSIC.H"

UINT32 get_time();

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


int main() {
    UINT32 timeThen, timeNow, timeElapsed;

    printf("Music test. Press any key to quit.\n");

    start_music();
    timeThen = get_time();

    /* loop until a key is pressed */
    while (Cconis() == 0) {
        timeNow = get_time();

        if (timeNow > timeThen) {
            timeElapsed = timeNow - timeThen;

            update_music(timeElapsed);

            timeThen = timeNow;
        }
    }

    stop_sound();
    printf("EXIT\n");


    return 0;
}
