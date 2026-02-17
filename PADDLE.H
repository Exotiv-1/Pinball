/*
File Name: PADDLE.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Defines the Paddle structure and declares function for controlling
paddle slants

*/

#ifndef PADDLE_H
#define PADDLE_H

#include "TYPES.H"

#define PADDLE_WIDTH  32
#define PADDLE_HEIGHT 16

typedef struct {
    int x;   /* current x postion */
    int y;   /* current y postion */
    int current_slant;  /* the slant of the paddle 0-2*/ 
    int is_rising;  /*1 for rising, 0 for not rising*/
} Paddle;

/* updates paddle's slant based on if is_rising is 1 or 0 */
void update_paddle_slant(Paddle *paddle);


#endif