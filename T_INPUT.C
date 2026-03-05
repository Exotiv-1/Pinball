/*
File Name: T_INPUT.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifing the input module implementation.
============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_input
4. To run, type t_input.tos
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <stdio.h>
#include "INPUT.H"


int main() {
    char key = '\0';

    printf("\n ============================== Input Module Test ==============================\n");
    printf("Press any key.\n");
    printf("Press 'q' or 'Q' to quit the test.\n");


    while (key != 'q' && key != 'Q') {

        /*Check if a key was pressed*/
        if (has_input()) {
            key = get_input(); /*read the key*/

            printf("You pressed: '%c' (ASCII: %d)\n", key, key);
        }
    }

    printf("EXIT\n");


    return 0;
}