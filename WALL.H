/*
File Name: WALL.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Wall structure

*/

#ifndef WALL_H
#define WALL_H

#include "TYPES.H"

typedef struct {
    UINT16 x;   /* current x postion */
    UINT16 y;   /* current y postion */
    UINT16 width;   /* wall's width in pixels*/
    UINT16 height;  /* wall's height in pixels*/
} Wall;

#endif