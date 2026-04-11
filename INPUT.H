/*
File Name: INPUT.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the input functions for the game, including the custom IKBD ISR and a circular queue.

*/

#ifndef INPUT_H
#define INPUT_H
#include "TYPES.H"

typedef void (*Vector)();

#define IKBD_VECTOR_NUM 70
#define QUEUE_SIZE  256

/* 
called in the assembly ISR wrapper

Verifies the IKBD 6850 is asserting IRQ, checks that a byte is waiting in the RDR,
then enqueues the received scancode
*/
void ikbd_handler();

/* installs custom IKBD ISR */
void install_ikbd();

/* restores the original IKBD ISR when the program is done using the custom IKBD ISR */
void restore_ikbd();


/* Returns 1 if queue contains no bytes, 0 otherwise. */
int is_empty();

/* 
Removes and returns the oldest byte from the front of the queue 
Assumption: is_empty() was called and returned 0 before calling this function
*/
UINT8 dequeue();



/* old TOS input functions */

/*
 checks if there is any pending keyboard input from the user waiting to be processed.
 Returns 1 if the input is pending, 0 otherwise
*/
int has_input();

/*
 Reads the character from the keyboard without echoing it to the screen.
 Returns the char that was pressed by the user.
 Assumes has_input() was called and returned true.
*/
char get_input();




#endif