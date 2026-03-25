#include "psg.h"

void write_psg(int reg, UINT8 val){

    if ((reg >= 0 && reg <= 15) && (val >= 0 && val <= 255))
    {
        volatile char *PSG_reg_select = 0xFF8800;
        volatile char *PSG_reg_write = 0xFF8802;

        long old_ssp = Super(0);

        *PSG_reg_select = reg;
        *PSG_reg_write = val;

        Super(old_ssp);
    }
}



