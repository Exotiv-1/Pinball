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

/* 
    checks for overlap between the ball and all the walls. If a collision occurs, 
    it updates the balls position and reverses its velocity based on the wall it hits.
*/
void check_wall_collisions(Model *model);

/* 
    checks for overlap between the ball and all the bumpers. If a collision occurs, 
    it adds the bumper's point value to the score and updates the balls position and 
    reverses its velocity based on where the ball hit the bumper.
*/
void check_bumper_collisions(Model *model);

/* 
    checks for overlap between the ball and the paddles. If a collision occurs, 
    it does a vertical rebound based on the current slant of the paddles, and
    a horizontal rebound based on which half of the paddle was hit.
*/
void check_paddle_collisions(Model *model);

/* 
    checks for if the ball has fallen bellow the paddles (y > 390).
    If it has, it decrements the remaining balls and resets the ball to
    the launch lane, or triggers the game over state if no balls remain.
*/
void check_drain_condition(Model *model);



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