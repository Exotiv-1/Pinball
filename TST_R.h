#ifndef TST_R_H
#define TST_R_H

#include "raster.h" 


/* CONSTANTS*/

#define BYTES_PER_SCREEN 8000


/* FUNCTION PROTOTYPES*/

/* System & Helper Functions */
void disable_cursor();
void fill_screen(UINT32 *base, UINT32 pattern);



/* TEST  FOR CLEAR_REGION()*/

void clr_region_test_every_col_row();
void clr_region_test_every_width();
void clr_region_test_rectangle(UINT16 row, UINT16 col, UINT16 length, UINT16 width);
void clr_region_test_all_rows();

#endif