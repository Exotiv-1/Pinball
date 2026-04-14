/*
File Name: PSG.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the low-level hardware library functions for interacting
with Atari ST's PSG.

*/

#ifndef PSG_H
#define PSG_H

#include "TYPES.H" 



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
void write_psg(int reg, UINT8 val);

/*
Purpose: 
    Reads the value currently stored in a given PSG register.
    Used for testing purposes.
Input:   
    reg - The PSG register to read from (Valid range: 0-15).

Return:  
    The UINT8 value currently stored in the requested register.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored. Unlikely to be used in music/effects modules.

 */
UINT8 read_psg(int reg);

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
void set_tone(int channel, int tuning);

/*
Purpose: 
    Loads the volume register for the given channel.

Input: 
    channel - The target PSG channel (0 = A, 1 = B, 2 = C).
    volume  - The volume level to set.

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.
 */
void set_volume(int channel, int volume);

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
void enable_channel(int channel, int tone_on, int noise_on);

/*
Purpose: 
    Silences all PSG sound production.
Input:   None.

Output:  None.

Assumptions/Limitations: 
    Resets volume and disables tone/noise for all channels.
 */
void stop_sound();

/*
Purpose: 
    Loads the noise register with the given tuning.

Input:   
    tuning - The tuning value for the noise generator.

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored. Requires envelope generator usage.
 */
void set_noise(int tuning);

/*
Purpose: 
    Loads the PSG envelope control registers with the given shape and sustain duration.
Input:   
    shape   - The envelope shape to apply.
    sustain - The 16-bit sustain duration.

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.
 */
void set_envelope(int shape, UINT16 sustain);

/* used for toggling if psg will work with VBL ISR */
void psg_enter_isr_mode();
void psg_exit_isr_mode();




#endif 