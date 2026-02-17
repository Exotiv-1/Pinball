/*
File Name: PADDLE.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the logic for changing paddle slants

*/

#include "PADDLE.H"

void update_paddle_slant(Paddle *paddle) {

    if (paddle->is_rising == 1) {
        if (paddle->current_slant < 2) {
            paddle->current_slant++;
        }
    } else {
        if (paddle->current_slant > 0) {
            paddle->current_slant--;
        }
    }

}