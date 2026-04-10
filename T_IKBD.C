/*
File Name: T_IKBD.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifing the custom IKBD ISR implementation.
============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_ikbd
4. To run, type t_ikbd.tos
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <stdio.h>
#include "INPUT.H"

int main() {
    UINT8 scancode;

    install_ikbd();
    printf("IKBD TEST.\n");
    printf("Press any keys to see raw IKBD bytes or press ESC to quit.\n");

    while (1) {
        if (byte_ready()) {
            scancode = read_byte();
            printf("Byte: 0x%02X\n", scancode);

            if (scancode == 1) { /*ESC*/
                printf("EXIT.\n");
                break;
            }
        }

    }


    restore_ikbd();
    return 0;
}
