#include "raster.h"
#include "TST_R.h"
#include <stdio.h>
#include <osbind.h>

int main()
{

    clr_region_test_every_col_row();
    
    return 0;
}

/* TEST FUNCTIONS FOR CLEAR_REGION()*/


void clr_region_test_all_rows()
{
    UINT32 *base32 = Physbase();
    int i; 
    disable_cursor();
   
    for (i = 0 ; i <= 400; i++) {
        fill_screen(base32, -1); /* Set screen to all black (all 1s) */
        Cnecin();                        /* Wait for key press */
        clear_region(base32, 0, 0, i, 640); 
        Cnecin();  
    }
}

void clr_region_test_rectangle(UINT16 row, UINT16 col, UINT16 length, UINT16 width)
{
    UINT32 *base32 = Physbase();
    disable_cursor();

    fill_screen(base32, -1);
    Cnecin();
    
    clear_region(base32, row, col, length, width);
    Cnecin();  
}

void clr_region_test_every_width()
{
    UINT32 *base32 = Physbase();
    int i; 
    disable_cursor();
   
    for (i = 0 ; i <= 640; i++) {
        fill_screen(base32, -1);
        Cnecin();
        
        clear_region(base32, 0, 0, 400, i);
        Cnecin();  
    }
}

void clr_region_test_every_col_row()
{
    UINT32 *base32 = Physbase();
    int i; 
    int j;
    disable_cursor();

    for (i = 0; i <= (640 - 80); i += 20) {
        for(j = 0; j <= (400 - 80); j += 20) {
            
            fill_screen(base32,-1);
            Cnecin();
            clear_region(base32, j, i, 80, 80);
            Cnecin();
        }
    }
}

/* HELPER FUNCTIONS*/


void disable_cursor()
{
    printf("\033f");
    fflush(stdout);
}

void fill_screen(UINT32 *base, UINT32 pattern)
{
    register int i = 0;
    register UINT32 *loc = base;

    while (i++ < BYTES_PER_SCREEN)
        *(loc++) = pattern;
}




 