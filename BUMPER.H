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
    UINT16 x;   /* current x postion */
    UINT16 y;   /* current y postion */
    UINT16 value;   /* score value of bumper (25, 50, 100).*/
} Bumper;



#endif