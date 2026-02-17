#include "raster.h"

/*----- Function: clear_screen -----
v
 PURPOSE: Clears the entire screen.

 INPUT: Address(UINT32*): to the start of the screen

 OUTPUT: None

*/
void clear_screen(UINT32 *base){
    int i = 0;
    int bytes_per_screen = 8000;
    UINT32 *loc = base;
    UINT32 pattern = 0; 
    
    while(i  < bytes_per_screen){
        *(loc++) = pattern;
    }
}

