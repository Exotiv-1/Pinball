/*
File Name: ASYNCH.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the async events functions triggerd by user input
*/

#ifndef ASYNCH_H
#define ASYNCH_H

#include "MODEL.H"

/* The 'A' key is depressed */
void request_left_paddle_up(Model *model);

/* The 'A' key is released*/
void request_left_paddle_down(Model *model);

/* The 'D' key is depressed */
void request_right_paddle_up(Model *model);

/* The 'D' key is released */
void request_right_paddle_down(Model *model);

/* The 'Space' key is pressed */
void request_launch_ball(Model *model);

/* The 'Esc' key is pressed */
void request_quit(Model *model);


#endif