/*
File Name: RENDER.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the functions for every object to appear on the screen
 
*/

#ifndef RENDER_H
#define RENDER_H

#include "TYPES.H"
#include "MODEL.H"

/* renders the changing elements of the game. It uses the old_model to erase previous object positions and  
   the new_model to draw the updated object positions. */
void render_model(const Model *old_model, const Model *new_model, UINT32 *base32);

/* renders the static elements of the game like the wall and text that don't change during gameplay.
   this clears the screen once and renders the walls so they don't have to be redrawn every time*/
void render_background(const Model *model, UINT32 *base32);

/* plots the 16x16 ball bitmap at its current x, y position*/
void render_ball(const Ball *ball, UINT16 *base16);

/*plots the left paddle bitmap. Adjusts the bitmap used and the y-coordinate based on the slant position */
void render_left_paddle(const Paddle *paddle, UINT32 *base32);

/*plots the right paddle bitmap. Adjusts the bitmap used and the y-coordinate based on the slant position */
void render_right_paddle(const Paddle *paddle, UINT32 *base32);

/*plots the 32x32 bumper bitmap. Selects the correct bitmap based on the bumper's point value and whether it
  is currently in the dark version or light version */
void render_bumper(const Bumper *bumper, UINT32 *base32, int is_lit);

/* plots rectangles that represent the walls*/
void render_wall(const Wall *wall, UINT32 *base32);

/* plots the current score to the screen */
void render_score(UINT32 current_score, UINT8 *base8);

/* plots the remaining balls to the screen */
void render_balls_remaining(UINT16 balls_remaining, UINT8 *base8);




#endif