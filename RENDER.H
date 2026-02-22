/*
File Name: RENDER.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the functions for every object to appear on the screen
 
*/

#ifndef RENDER_H
#define RENDER_H

#include "TYPES.H"
#include "MODEL.H"


void render_model(const Model *model, UINT32 *base32);

void render_ball(const Ball *ball, UINT16 *base16);
void render_left_paddle(const Paddle *paddle, UINT32 *base32);
void render_right_paddle(const Paddle *paddle, UINT32 *base32);
void render_bumper(const Bumper *bumper, UINT32 *base32, int is_lit);
void render_wall(const Wall *wall, UINT32 *base32);
void render_score(UINT32 current_score, UINT8 *base8);


#endif