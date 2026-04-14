/*
File Name: INPUT.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the input functions for the game, including the custom IKBD ISR, a circular queue, and
mouse packet handling.

*/

#include "INPUT.H"
#include <osbind.h>

#define IKBD_STATUS_REG  ((volatile UINT8 *) 0xFFFC00)
#define IKBD_DATA_REG    ((volatile UINT8 *) 0xFFFC02)
#define MIDI_CONTROL_REG ((volatile UINT8 *) 0xFFFC04)

#define RX_FULL_BIT 0x01    /* status bit 0 = RDR full */
#define IRQ_BIT     0x80   /* status bit 7 = interrupt request*/

#define MFP_IMRB    ((volatile UINT8 *) 0xFFFA15) /* MFP interrupt mask register B*/
#define IMR_BIT     0x40    /* bit 6 is IKBD/MIDI interrupt mask bit */

#define KEYBOARD_STATE  0   /* default state */
#define MOUSE_X_STATE   1   /* recieved mouse header, so next byte is delta x */
#define MOUSE_Y_STATE   2   /* recieved delta x so next byte is delta y */

/* mouse packet header is 111110LR */
#define MOUSE_HDR_MASK   0xF8    /* high 5 bits of mouse header are always 11111*/
#define MOUSE_HDR_VALUE  0xF8    /* expected value when masked */
#define MOUSE_LOW_MASK   0x03    /* low 2 bits of mouse header are L and R button states */

typedef void (*Vector)();

static volatile int ikbd_state = KEYBOARD_STATE;
static volatile int mouse_x = 0;    /* current mouse x position */
static volatile int mouse_y = 0;    /* current mouse y position*/
static volatile UINT8 mouse_buttons = 0;



void ikbd_isr(); /* assembly ISR label */
static Vector install_vector(int num, Vector new_vector);
static void enqueue(UINT8 byte);

static Vector saved_vector = (Vector)0; /* saves original IKBD ISR so it can be restored later */
static UINT8 saved_midi_control = 0;    /* saves original MIDI control value */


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
    long old_ssp = Super(0);
    saved_midi_control = *MIDI_CONTROL_REG;     /* save current value */
    *MIDI_CONTROL_REG = saved_midi_control & ~IRQ_BIT;   /* clear bit 7 to disable MIDI interrupts */
    Super(old_ssp);

    saved_vector = install_vector(IKBD_VECTOR_NUM, ikbd_isr);
}

/* restores the original IKBD ISR when the program is done using the custom IKBD ISR */
void restore_ikbd() {
    long old_ssp;
    install_vector(IKBD_VECTOR_NUM, saved_vector);

    old_ssp = Super(0);
    *MIDI_CONTROL_REG = saved_midi_control;   /* restore original MIDI control value */
    Super(old_ssp);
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
    UINT8 byte;

    /* verify the 6850 is asserting IRQ */
    if ((status & IRQ_BIT) == 0) {
        return;
    }

    /* check if RDR is full */
    if ((status & RX_FULL_BIT) == 0) {
        return;
    }

    byte = *IKBD_DATA_REG;

    if (ikbd_state == KEYBOARD_STATE) {
        if ((byte & MOUSE_HDR_MASK) == MOUSE_HDR_VALUE) {
            mouse_buttons = byte & MOUSE_LOW_MASK;
            ikbd_state = MOUSE_X_STATE;     /* next byte will be the delta x */
        } else {
            enqueue(byte);      /* not a mouse header so keyboard make/break byte*/
        }
    } else if (ikbd_state == MOUSE_X_STATE) {
        mouse_y += (INT8)byte;
        ikbd_state = MOUSE_Y_STATE;     /* next byte will be the delta y */
    } else {
        mouse_x += (INT8)byte;
		if (mouse_y < 0) mouse_y = 0;
		if (mouse_y > 624) mouse_y = 624; 
		if (mouse_x < 0) mouse_x = 0;
		if (mouse_x > 384) mouse_x = 384;  
        ikbd_state = KEYBOARD_STATE;    /* mouse packet is complete, back to default */
    }
	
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


/* returns the current mouse x position */
int get_mouse_x() {
    return mouse_x;
}

/* returns the current mouse y position */
int get_mouse_y() {
    return mouse_y;
}

/* 
returns the current mouse buttons states 
Bit 1 is left button, Bit 0 is right button
*/
UINT8 get_mouse_buttons() {
    return mouse_buttons;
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