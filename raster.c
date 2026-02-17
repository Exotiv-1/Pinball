#include "raster.h"
#include <stdio.h>
#include <osbind.h>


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

    while(i++  < bytes_per_screen){
        *(loc++) = pattern;
    }
}

/*----- Function: clear_region -----

 PURPOSE: Clear a region of the screen. The section is specified by the coordinates of the top left corner, and the height and width of the region.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the region
        Length: the lenth (number of rows) in pixels of the region
        Width: the width (number of columns) in pixels of the region

 OUTPUT: None

*/
void clear_region(UINT32 *base, UINT16 row, UINT16 col, UINT16 length, UINT16 width){
    int screen_size32 = 20;
    UINT32 *strting_base = (base + col+ row* screen_size32);
    int i = 0;
    UINT32 pattern = 0; 
    int j = 0;
    UINT32 *loc;
    
    while(i++ < length){
        loc = strting_base;
        while(j++ < width){
            
            *(loc++) = pattern;
        }
        j = 0;
        strting_base = (strting_base + screen_size32);
    }
}


  
  