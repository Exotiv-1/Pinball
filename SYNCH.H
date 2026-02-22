/*
File Name: SYNCH.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the synch events functions that updates the model on every clock tick
(1/70th of a second)
*/

#ifndef SYNCH_H
#define SYNCH_H

#include "MODEL.H"

/* process all the timed events such as moving ball, updating slants, and applying gravity */
void process_synch_events(Model *model);

#endif