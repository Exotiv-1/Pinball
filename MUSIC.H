#ifndef MUSIC_H
#define MUSIC_H

#include "types.h"

/* Purpose: Starts playback of the 4-note loop */
void start_music();                                 /* [cite: 46] */

/* Purpose: Checks the 70Hz clock to see if it's time for the next note */
void update_music(UINT32 time_elapsed);             /* [cite: 48] */

#endif