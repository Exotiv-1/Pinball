/*
File Name: COND.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the condition-based events functions for resolving collisions, scoring, and game over.
*/

#ifndef COND_H
#define COND_H

#include "MODEL.H"

/*calls after synch events. Checks for ball-wall collisions,
ball-bumper collisions, ball-paddle collisions, and ball drain*/
void process_cond_events(Model *model);

#endif