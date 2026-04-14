/*
File Name: VBL.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the functions for the VBL ISR 

*/


#ifndef VBL_H
#define VBL_H

#include "TYPES.H"
#include "MODEL.H"


#define VBL_VECTOR_NUM  28


/* 
called from the VBL assembly ISR wrapper

updates music, processes synch and cond events, then sets render request flag
*/
void vbl_handler();


/* 
installs custom VBL ISR 

Parameters:
    model - pointer to the game model

*/
void install_vbl(Model *model);

/* restores the original VBL ISR when the program is done using the custom VBL ISR */
void restore_vbl();

/* returns 1 if the VBL ISR has signalled that a new frame should be rendered, 0 otherwise */
int get_render_request();

/* clears the render request flag after the main loop has rendered a frame*/
void clear_render_request();






#endif