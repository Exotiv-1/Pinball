/*
File Name: BUMPER.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Bumper structure

*/

#ifndef BUMPER_H
#define BUMPER_H

#include "TYPES.H"

#define BUMPER_WIDTH  32
#define BUMPER_HEIGHT 32

typedef struct {
    int x;   /* current x postion */
    int y;   /* current y postion */
    UINT16 value;   /* score value of bumper (25, 50, 100).*/
    int is_lit; /* 0 = dark version, 1 = light version */
    int flash_timer;    /* control speed of flash */
} Bumper;

/* changes between the light version and dark version so it looks like the bumper is flashing*/
void update_bumper_flash(Bumper *bumper);



#endif