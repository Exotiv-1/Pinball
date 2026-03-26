/*
File Name: PSG.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the low-level hardware library functions for interacting
with Atari ST's PSG.

*/

#include <osbind.h>
#include "PSG.H"

volatile UINT8 *psg_reg_select = 0xFF8800;
volatile UINT8 *psg_reg_write = 0xFF8802;

/*
Purpose: 
    Writes the given byte value to the given PSG register.
    This is a helper routine to be used by other functions in this module.

Input:
    reg - The PSG register to write to (Valid range: 0-15).
    val - The byte value to write (Valid range: 0-255).

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.

 */
void write_psg(int reg, UINT8 val) {
    long old_ssp;

    if ((reg >= 0 && reg <= 15) && (val >= 0 && val <= 255)) {
        
        old_ssp = Super(0);

        *psg_reg_select = reg;
        *psg_reg_write = val;

        Super(old_ssp);
    }

}


















/*
Purpose: 
    Loads the tone registers (coarse and fine) for the given channel.

Input:
    channel - The target PSG channel (0 = A, 1 = B, 2 = C).
    tuning  - The 12-bit tuning value to set.

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.

 */
void set_tone(int channel, int tuning) {

    if ((channel >= 0 && channel <= 2) && (tuning >= 0 && tuning <= 4095)) {

        int reg = channel * 2; /* each channel uses 2 registers for tone. (eg. A uses 0 and 1)*/

        int corase_tone = (tuning >> 8) & 0xF; /* get the top 4 bits */
        int fine_tone = tuning & 0xFF;  /* mask to get the bottom 8 bits */

        write_psg(reg, fine_tone);
        write_psg(reg + 1, corase_tone);
    }
}
















































/*
Purpose: 
    Turns the given channel's tone and/or noise signals on or off.
Input:   
    channel  - The target PSG channel (0 = A, 1 = B, 2 = C).
    tone_on  - Boolean flag for tone (0 = off, 1 = on).
    noise_on - Boolean flag for noise (0 = off, 1 = on).

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.
 */
void enable_channel(int channel, int tone_on, int noise_on) {
    if ((channel >= 0 && channel <= 2) && (tone_on == 0 || tone_on == 1) && (noise_on == 0 || noise_on == 1)) {

        UINT8 settings = read_psg(7); /* read the current mixer state */
    
        /* for mixer 0 means on and 1 is off */
        if (tone_on) {
            settings &= ~(1 << channel); /* clear the bit to turn on */
        } else {
            settings |= (1 << channel);  /* set the bit to turn off */
        }

        /* noise bits are 3 bits to the left of tone bits */
        if (noise_on) {
            settings &= ~(1 << (channel + 3)); /* clear the specific bit to turn on */
        } else {
            settings |= (1 << (channel + 3));  /* set the specific bit to turn off */
        }

        write_psg(7, settings);
    
    }
}

