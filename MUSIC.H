/*
File Name: MUSIC.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Delcare the music functions for playing background music.
*/

#ifndef MUSIC_H
#define MUSIC_H

#include "TYPES.H"

typedef struct {
    UINT16 pitch;
    UINT16 duration; 
} Note;

/* Purpose: Starts playback of the two channel loop */
void start_music();                                 

/* Purpose: Checks the 70Hz clock to see if it's time for the next note */
void update_music(UINT32 time_elapsed);             

#endif