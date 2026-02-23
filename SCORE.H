/*
File Name: SCORE.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Score structure and declares the functions for changing game score
 
*/


#ifndef SCORE_H
#define SCORE_H

#include "TYPES.H"

typedef struct {
    int x;   /* current x postion */
    int y;   /* current y postion */
    UINT32 value; 
} Score;


void score_add(Score *score, UINT32 points);
void score_reset(Score *score);
void update_score_display(Score *score);

#endif