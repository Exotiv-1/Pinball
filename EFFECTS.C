/*
File Name: EFFECTS.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the functions for sound effects.

*/

#include "EFFECTS.H"
#include "PSG.H"
#include "NOTES.H"

#define CHANNEL_C 2  

/* Purpose: Plays rough crash sound that fades out */
void play_ball_drain_effect(){
    set_tone(CHANNEL_C, C2);
    set_noise(31);
    set_volume(CHANNEL_C, 16); 
    set_envelope(9, 0x2000);
    enable_channel(CHANNEL_C, 1, 1);
}

/* Purpose: Plays high-pitched ping (Condition-based: Bumper Hit) */
void play_score_ping_effect(){
    set_tone(CHANNEL_C, A8);
    set_volume(CHANNEL_C, 16); 
    set_envelope(0, 0x1000); 
    enable_channel(CHANNEL_C, 1, 0);

}     

/* Purpose: Plays a really short pop sound */
void play_paddle_hit_effect(){
    set_noise(12);
    set_volume(CHANNEL_C, 16); 
    set_envelope(0, 0x0600); 
    enable_channel(CHANNEL_C, 0, 1);

}                   
