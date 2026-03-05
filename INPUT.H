/*
File Name: INPUT.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the input functions for the game.

*/

#ifndef INPUT_H
#define INPUT_H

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