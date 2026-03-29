/*
File Name: MUSIC.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the music functions for playing background music.
*/


#include "MUSIC.H"
#include "NOTES.H"
#include "PSG.H"

#define NUM_NOTES   64

/* the song was inspired by Mike Tyson's Punch-Out!! - "Fight Theme" */
static const Note track1[NUM_NOTES] = {
    /* bar 1 */
    {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {C4, EIGHTH}, {C4, EIGHTH}, {B4, EIGHTH},

    /* bar 2 */
    {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, 

    /* bar 3 */
    {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {A4, EIGHTH}, {A4, EIGHTH}, {B4, EIGHTH},

    /* bar 4 */
    {REST, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {REST, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {REST, EIGHTH}, {B4, EIGHTH},

    /* bar 5 (same as bar 1)*/
    {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {A3, EIGHTH}, {C4, EIGHTH}, {C4, EIGHTH}, {B4, EIGHTH},

    /* bar 6 (same as bar 2)*/
    {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, {G3, EIGHTH}, 

    /* bar 7 (same as bar 3)*/
    {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {F3, EIGHTH}, {A4, EIGHTH}, {A4, EIGHTH}, {B4, EIGHTH},

    /* bar 8 (same as bar 4) */
    {E3, EIGHTH}, {REST, EIGHTH}, {E3, EIGHTH}, {E3, EIGHTH}, {REST, EIGHTH}, {E3, EIGHTH}, {E3, EIGHTH}, {E3, EIGHTH} 

};

static const Note track2[NUM_NOTES] = {
    /* bar 1 */
    {C4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {E4, EIGHTH}, {E4, EIGHTH}, {D4, EIGHTH},

    /* bar 2 */
    {B4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, 

    /* bar 3 */
    {A4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {C4, EIGHTH}, {C4, EIGHTH}, {D4, EIGHTH},

    /* bar 4 */
    {G4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {G4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {G4, EIGHTH}, {D4, EIGHTH},

    /* bar 5 (same as bar 1) */
    {C4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {E4, EIGHTH}, {E4, EIGHTH}, {D4, EIGHTH},

    /* bar 6 (same as bar 2) */
    {B4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, 

    /* bar 7 (same as bar 3) */
    {A4, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {REST, EIGHTH}, {C4, EIGHTH}, {C4, EIGHTH}, {D4, EIGHTH},

    /*bar 8 (same as bar 4)*/
    {G4S, EIGHTH}, {REST, EIGHTH}, {G4S, EIGHTH}, {B4, EIGHTH}, {REST, EIGHTH}, {E5, EIGHTH}, {D5, EIGHTH}, {B4, EIGHTH} 

};

/* track the current state of the song */
static int current_note_index = 0;
static int ticks_remaining = 0;


/* Purpose: Starts playback of the two channel loop */
void start_music() {
    /* reset state to the start of the song */
    current_note_index = 0;
    ticks_remaining = track1[0].duration;

    /* enable tone on both channels A and B */
    enable_channel(0, 1, 0);
    enable_channel(1, 1, 0);


    if (track1[0].pitch == REST) {
        set_volume(0, 0);
    } else {
        /* play the first note */
        set_volume(0, 13);
        set_tone(0, track1[0].pitch);
    }

    if (track2[0].pitch == REST) {
        set_volume(1, 0);
    } else {
        /* play the first note for the other track */
        set_volume(1, 13);
        set_tone(1, track2[0].pitch);
    }


}   


/* Purpose: Checks the 70Hz clock to see if it's time for the next note */
void update_music(UINT32 time_elapsed) {

    ticks_remaining -= time_elapsed;

    /* catches negative values in case lag messes up the timer */
    if (ticks_remaining <= 0) {
        /* advance to next note in array */
        current_note_index = (current_note_index + 1) % NUM_NOTES;

        if (track1[current_note_index].pitch == REST) {
            set_volume(0, 0);
        } else {
            /* play the current note */
            set_volume(0, 13);
            set_tone(0, track1[current_note_index].pitch);
        }

        if (track2[current_note_index].pitch == REST) {
            set_volume(1, 0);

        } else {
            /* play the current note for the other track */
            set_volume(1, 13);
            set_tone(1, track2[current_note_index].pitch);
        }

        /* using += instead of = to carry over any negative remainder from prev countdown */
        ticks_remaining += track1[current_note_index].duration;
    }


}           

