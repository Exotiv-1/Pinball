/*
File Name: MUSIC.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the music functions for playing background music.
*/


#include "MUSIC.H"
#include "NOTES.H"
#include "PSG.H"

#define NUM_NOTES 8

/* assuming 120 BMP */
#define WHOLE       140
#define HALF        70
#define QUARTER     35
#define EIGHT       17
#define SIXTEENTH   8

static const Note song[NUM_NOTES] = {
    {C3, HALF},
    {D3, HALF},
    {E3, HALF},
    {F3, HALF},
    {G3, HALF},
    {A3, HALF},
    {B3, HALF},
    {C4, HALF}

};

/* track the current state of the song */
static int current_note_index = 0;
static int ticks_remaining = 0;


/* Purpose: Starts playback of the 4-note loop */
void start_music() {
    /* reset state to the start of the song */
    current_note_index = 0;
    ticks_remaining = song[0].duration;

    /* set channel A volume and enable the tone */
    set_volume(0, 13);
    enable_channel(0, 1, 0);

    /* play the first note */
    set_tone(0, song[0].pitch);

}   


/* Purpose: Checks the 70Hz clock to see if it's time for the next note */
void update_music(UINT32 time_elapsed) {

    ticks_remaining -= time_elapsed;

    /* catches negative values in case lag messes up the timer */
    if (ticks_remaining <= 0) {
        /* advance to next note in array */
        current_note_index = (current_note_index + 1) % NUM_NOTES;

        set_tone(0, song[current_note_index].pitch);

        /* using += instead of = to carry over any negative remainder from prev countdown */
        ticks_remaining += song[current_note_index].duration;
    }


}           

