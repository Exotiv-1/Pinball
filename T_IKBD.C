/*
File Name: T_IKBD.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifing the custom IKBD ISR, circular queue, and mouse packet handling.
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
    int prev_mouse_x, prev_mouse_y;
    UINT8 prev_mouse_buttons;

    install_ikbd();
    prev_mouse_x = get_mouse_x();
    prev_mouse_y = get_mouse_y();
    prev_mouse_buttons = get_mouse_buttons();


    printf("IKBD TEST.\n");
    printf("Press any keys to see IKBD bytes.\n Move or click the mouse to see mouse state updates, or press ESC to quit.\n");

    while (1) {
        /* keyboard test*/
        if (!is_empty()) {
            scancode = dequeue();
            printf("Byte: 0x%02X\n", scancode);

            if (scancode == 1) { /*ESC*/
                printf("EXIT.\n");
                break;
            }
        }

        /* mouse test */
        if ((get_mouse_x() != prev_mouse_x) || (get_mouse_y() != prev_mouse_y) || (get_mouse_buttons() != prev_mouse_buttons)) {

            prev_mouse_x = get_mouse_x();
            prev_mouse_y = get_mouse_y();
            prev_mouse_buttons = get_mouse_buttons();

            printf("Mouse: x = %d, y = %d | Buttons = 0x%02X\n", prev_mouse_x, prev_mouse_y, prev_mouse_buttons);
        }

    }

    restore_ikbd();
    return 0;
}
