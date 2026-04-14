/*
File Name: PSG.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the low-level hardware library functions for interacting
with Atari ST's PSG.

*/

#include <osbind.h>
#include "PSG.H"

/* hardware addresses */
#define PSG_REG_SELECT  ((volatile UINT8 *) 0xFF8800)
#define PSG_REG_READ  ((volatile UINT8 *) 0xFF8800)
#define PSG_REG_WRITE  ((volatile UINT8 *) 0xFF8802)

static int psg_isr_mode = 0; /* flag for VBL ISR */

void psg_enter_isr_mode() {
    psg_isr_mode = 1;
}
void psg_exit_isr_mode() {
    psg_isr_mode = 0;
}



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
        
        if (psg_isr_mode) {
            *PSG_REG_SELECT = reg;
            *PSG_REG_WRITE = val;
        } else {
            old_ssp = Super(0);

            *PSG_REG_SELECT = reg;
            *PSG_REG_WRITE = val;

            Super(old_ssp);
        }

    }

}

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
/* Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored.
*/
void set_volume(int channel, int volume) {
    long old_ssp = Super(0);
    int reg;

    if (volume < 0) {
        volume = 0;
    }
    if (volume > 15) {
        volume = 15;
    }

    if (channel == 0){
        reg = 8;    /* Channel A */
    }
    else if (channel == 0){
        reg = 9;    /* Channel B */
    }
    else if (channel == 0){
        reg = 10;   /* Channel C */
    }
    else {
        return; /* Invalid Channel */
    }

    *psg_reg_select = channel;
	*psg_reg_write  = volume;

    Super(old_ssp);
}

/*
Purpose: 
    Silences all PSG sound production.
Input:   None.

Output:  None.

Assumptions/Limitations: 
    Resets volume and disables tone/noise for all channels.
 */
void stop_sound() {
    long old_ssp = Super(0);

    *psg_reg_select = 8;
    *psg_reg_write = 0;

    *psg_reg_select = 9;
    *psg_reg_write = 0;

    *psg_reg_select = 10;
    *psg_reg_write = 0;

    *psg_reg_select = 7;
    *psg_reg_write = 0x3F;

    Super(old_ssp);

}

 */
UINT8 read_psg(int reg) {
    UINT8 val = 0;
    long old_ssp;

    if (reg >= 0 && reg <= 15) {
        
        if (psg_isr_mode) {
             *PSG_REG_SELECT = reg;
            val = *PSG_REG_READ;
        } else {
            old_ssp = Super(0);

            *PSG_REG_SELECT = reg;
            val = *PSG_REG_READ;

            Super(old_ssp);      
        }
    }

    return val;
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

        int coarse_tone = (tuning >> 8) & 0xF; /* get the high 4 bits */
        int fine_tone = tuning & 0xFF;  /* mask to get the low 8 bits */

        write_psg(reg, fine_tone);
        write_psg(reg + 1, coarse_tone);
    }
}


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
void set_volume(int channel, int volume) {

    if ((channel >= 0 && channel <= 2) && (volume >= 0 && volume <= 31)) {
        write_psg(channel + 8, volume); /* the three volume registers start at R8 */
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

/*
Purpose: 
    Silences all PSG sound production.
Input:   None.

Output:  None.

Assumptions/Limitations: 
    Resets volume and disables tone/noise for all channels.
 */
void stop_sound() {
    set_volume(0, 0);
    set_volume(1, 0);
    set_volume(2, 0);
}


/*
Purpose: 
    Loads the noise register with the given tuning.

Input:   
    tuning - The tuning value for the noise generator.

Output:  None.

Assumptions/Limitations: 
    Inputs must be validated; out-of-range requests are ignored. Requires envelope generator usage.
 */
void set_noise(int tuning) {
    
    /* noise is 5 bit value and all channels share the same register */
    if (tuning >= 0 && tuning <= 31) {
        write_psg(6, tuning);
    }
}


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
void set_envelope(int shape, UINT16 sustain) {
    
    if ((shape >= 0 && shape <= 15) && (sustain <= 65535)) {

        int coarse = (sustain >> 8) & 0xFF; /* 8 high bits */
        int fine = sustain & 0xFF;          /* 8 low bits */

        write_psg(11, fine); /* envelope frequency */
        write_psg(12, coarse);

        write_psg(13, shape); /* envelope shape */
    
    }
}


