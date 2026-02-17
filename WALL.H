#ifndef WALL_H
#define WALL_H

#include "TYPES.H"

typedef struct {
    UINT16 x;   /* current x postion */
    UINT16 y;   /* current y postion */
    UINT16 width;   /* wall's width */
    UINT16 height;  /* wall's height */
} Wall;

#endif