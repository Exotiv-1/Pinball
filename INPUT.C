/*
File Name: INPUT.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the input functions for the game, including the custom IKBD ISR and a circular queue.

*/

#include "INPUT.H"
#include <osbind.h>

#define IKBD_STATUS_REG ((volatile UINT8 *) 0xFFFC00)
#define IKBD_DATA_REG   ((volatile UINT8 *) 0xFFFC02)

#define RX_FULL_BIT 0x01    /* status bit 0 = RDR full */
#define IRQ_BIT     0x80   /* status bit 7 = interrupt request*/

#define MFP_IMRB    ((volatile UINT8 *) 0xFFFA15) /* MFP interrupt mask register B*/
#define IMR_BIT     0x40    /* bit 6 is IKBD/MIDI interrupt mask bit */


void ikbd_isr(); /* assembly ISR label */
static Vector install_vector(int num, Vector new_vector);
static void enqueue(UINT8 byte);

static Vector saved_vector = (Vector)0; /* saves original IKBD ISR so it can be restored later */

/* circular queue */
static volatile UINT8 queue[QUEUE_SIZE];
static volatile UINT8 front = 0;
static volatile UINT8 rear = 0;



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
adds one byte to the current rear position and advances rear forward by one. 
If the queue is full the byte is dropped to avoid overwritting unread data 
*/
static void enqueue(UINT8 byte) {
    UINT8 next_rear = rear + 1;     /* UINT8 wraps at 256 == QUEUE_SIZE */

    /* queue not full */
    if (next_rear != front) {
        queue[rear] = byte;
        rear = next_rear;  

    }

}


/* 
called in the assembly ISR wrapper

Verifies the IKBD 6850 is asserting IRQ, checks that a byte is waiting in the RDR,
then enqueues the received scancode
*/
void ikbd_handler() {
    UINT8 status = *IKBD_STATUS_REG;

    /* verify the 6850 is asserting IRQ */
    if ((status & IRQ_BIT) == 0) {
        return;
    }

    /* check if RDR is full */
    if ((status & RX_FULL_BIT) == 0) {
        return;
    }

    enqueue(*IKBD_DATA_REG);

}


/* Returns 1 if queue contains no bytes, 0 otherwise. */
int is_empty() {
    return front == rear;
}

/* 
Removes and returns the oldest byte from the front of the queue 
Assumption: is_empty() was called and returned 0 before calling this function
*/
UINT8 dequeue() {
    UINT8 byte;

    /* start of critical section */
    long old_ssp = Super(0);
    *MFP_IMRB &= ~IMR_BIT;  /*mask IKBD IRQ*/

    /* read and advance */
    byte = queue[front];
    front += 1;  

    /* end of critical section */
    *MFP_IMRB |= IMR_BIT;  /*unmask*/
    Super(old_ssp);
    return byte;

}





/* old TOS based functions */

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