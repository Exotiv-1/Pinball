/*
File Name: SCORE.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Score structure and declares the functions for changing game score
 
*/


#ifndef SCORE_H
#define SCORE_H

#include "TYPES.H"

typedef struct {
    UINT16 x;   /* current x postion */
    UINT16 y;   /* current y postion */
    UINT32 value; 
} Score;


void score_add(Score *score, UINT16 points);
void score_reset(Score *score);

#endif