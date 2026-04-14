/*
File Name: T_FX.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifing the sound effects module implementation.
============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_fx
4. To run, type t_fx.tos
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <stdio.h>
#include <osbind.h>
#include "PSG.H"
#include "EFFECTS.H"


int main() {
    char ascii;
    int quit = 0;


    printf("Sound Effects Test\n");
    printf("-------------------------\n");
    printf("Press 1 to play ball drain \n");
    printf("Press 2 to play bumper hit noise \n");
    printf("Press 3 to play play paddle raise noise \n");
    printf("Press Esc to QUIT\n");
    

    while(!quit) {
        if (Cconis()) {
            ascii = (char)(Cnecin() & 0xFF);

            if (ascii == '1') {
                printf("Playing ball drain \n");
                play_ball_drain_effect();
            } else if (ascii == '2') {
                printf("Playing bumper hit noise \n");
                play_score_ping_effect();               
            } else if (ascii == '3') {
                printf("Playing paddle hit noise \n");
                play_paddle_hit_effect();                
            } else if (ascii == 27) {   /* Esc */
                quit = 1;
            }
        }
    }

    stop_sound();
    printf("EXIT\n");


    return 0;

}