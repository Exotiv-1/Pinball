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


