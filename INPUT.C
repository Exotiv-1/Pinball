/*
File Name: INPUT.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the input functions for the game.

*/

#include "INPUT.H"
#include <osbind.h>


/*
 checks if there is any pending keyboard input from the user waiting to be processed.
 Returns 1 if the input is pending, 0 otherwise
*/
int has_input() {
    if (Cconis()) {
        return 1;
    }
    return 0;
}

/*
 Reads the character from the keyboard without echoing it to the screen.
 Returns the char that was pressed by the user.
 Assumes has_input() was called and returned true.
*/
char get_input() {
    return (char)Cnecin();
}