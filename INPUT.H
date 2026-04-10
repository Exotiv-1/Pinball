/*
File Name: INPUT.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the input functions for the game.

*/

#ifndef INPUT_H
#define INPUT_H
#include "TYPES.H"

typedef void (*Vector)();

#define IKBD_VECTOR_NUM 70

/* 
called in the assembly ISR 

The function checks whether the keyboard ACIA actually has a byte ready,
reads that byte, and stores it.
*/
void ikbd_handler();

/* installs custom IKBD ISR */
void install_ikbd();

/* restores the original IKBD ISR when the program is done using the custom IKBD ISR */
void restore_ikbd();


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



/* functions used for testing */

/* 
checks whether IKBD ISR has captured a byte yet
Returns 1 if a byte is ready to be read, 0 otherwise.
*/
int byte_ready();

/* returns the last byte captured by IKBD ISR */
UINT8 read_byte();




#endif