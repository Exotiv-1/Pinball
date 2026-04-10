/*
File Name: INPUT.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the input functions for the game.

*/

#include "INPUT.H"
#include <osbind.h>

#define IKBD_STATUS_REG ((volatile UINT8 *) 0xFFFC00)
#define IKBD_DATA_REG ((volatile UINT8 *) 0xFFFC02)

#define RX_FULL_BIT 0x01    /* status bit 0 = RDR full */
#define IRQ_BIT     0x80   /* status bit 7 = interrupt request*/


void ikbd_isr(); /* assembly ISR label */
static Vector install_vector(int num, Vector new_vector);

static Vector saved_vector = (Vector)0; /* saves original IKBD ISR so it can be restored later */

/* test states */
static volatile UINT8 last_byte = 0;
static volatile int ikbd_byte_ready = 0;

/* replaces TOS ISR with a custom ISR */
static Vector install_vector(int num, Vector new_vector) {
    Vector orig;
    Vector *vectp = (Vector *)((long)num << 2);
    long old_ssp = Super(0);
    orig = *vectp;
    *vectp = new_vector;

    Super(old_ssp);
    return orig;
}


/* installs custom IKBD ISR */
void install_ikbd() {
    saved_vector = install_vector(IKBD_VECTOR_NUM, ikbd_isr);
}

/* restores the original IKBD ISR when the program is done using the custom IKBD ISR */
void restore_ikbd() {
    install_vector(IKBD_VECTOR_NUM, saved_vector);
}


/* 
called in the assembly ISR 

The function checks whether the keyboard ACIA actually has a byte ready,
reads that byte, and stores it.
*/
void ikbd_handler() {
    UINT8 status = *IKBD_STATUS_REG;

    /* check interrupt request */
    if ((status & IRQ_BIT) == 0) {
        return;
    }

    /* check if there is a byte */
    if ((status & RX_FULL_BIT) == 0) {
        return;
    }

    last_byte = *IKBD_DATA_REG;
    ikbd_byte_ready = 1;

}


/* 
checks whether IKBD ISR has captured a byte yet
Returns 1 if a byte is ready to be read, 0 otherwise.
*/
int byte_ready() {
    return ikbd_byte_ready;
}

/* returns the last byte captured by IKBD ISR */
UINT8 read_byte() {
    ikbd_byte_ready = 0;
    return last_byte;
}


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