/*
File Name: COND.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the condition-based events function for resolving collisions, scoring, and game over.
*/

#ifndef COND_H
#define COND_H

#include "MODEL.H"

/*calls after synch events. Checks for ball-wall collisions,
ball-bumper collisions, ball-paddle collisions, and ball drain*/
void process_cond_events(Model *model);


/* checks if there is an overlap between the ball other objects like wall, paddle, and bumper
    
    Parameters:
        x1, y1 - the position of the first object (for example the ball)
        w1, h1 - the width and height of the first object
        x2, y2 - the position of the second object (for example the paddle)
        w2, h2 - the width and height of the second object

    Returns:
        1 if there is an overlap, 0 otherwise
*/

int check_collision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2);

#endif