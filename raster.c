#include "raster.h"
#include <stdio.h>
#include <osbind.h>
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400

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
    int row_siz32 = 20;
    UINT32 *strting_base = (base +(col >> 4)+ row* row_siz32);
    int i = 0;
    UINT32 pattern = 0; 
    int j = 0;
    UINT32 *loc;

    if (col >= 0 && col < SCREEN_WIDTH && row >= 0 && row < SCREEN_HEIGHT){
    
        while(i++ < length){
           loc = strting_base;
            while(j++ < width){
            
            *(loc++) &= pattern;
        }
            j = 0;
            strting_base = (strting_base + row_siz32);
    }
    }
}


/*----- Function: plot_pixel -----

 PURPOSE: Plots a single pixel on the screen.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the location of the pixel to plot

 OUTPUT: None

*/
void plot_pixel(UINT8 *base, UINT16 row, UINT16 col){
if (col >= 0 && col < SCREEN_WIDTH && row >= 0 && row < SCREEN_HEIGHT){
    *(base + row * 80 + (col >> 3)) |= 1 << (7 - (col & 7));
}
}

/*----- Function: plot_horizontal_line -----

 PURPOSE: Plot a hoizontal line on the screen. The horizontal line is specified by the leftmost pixel of the line and the length of the line.

 INPUT: Address(UINT8*): to the start of the screen
        Position(row,col): the coordinates of the leftmost pixel of the horizontal line
        Length: the lenth in pixels of the line

 OUTPUT: None
*/
void plot_horizontal_line(UINT32 *base, UINT16 row, UINT16 col, UINT16 length){
    UINT16 end;
	UINT16 x;
	UINT8 *b;
	
	if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH){
        return;
    }
    
	b = (UINT8 *)base;
    end = col + length;
    
    for (x = col; x < end; x++){
        if (x >= 0 && x < SCREEN_WIDTH && row >= 0 && row < SCREEN_HEIGHT)
		*(b + row * 80 + (x >> 3)) |= 1 << (7 - (x & 7));
    }
}

/*----- Function: plot_vertical_line -----

 PURPOSE: Plot a hoizontal line on the screen. The vertical line is specified by the topmost pixel of the line and the length of the line.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the topmost pixel of the vertical line
        Length: the lenth in pixels of the line

 OUTPUT: None
*/
void plot_vertical_line(UINT32 *base, UINT16 row, UINT16 col, UINT16 length){
    UINT16 end;
    UINT16 x;
    UINT8 *b;

    if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH){
        return;
    }

    b = (UINT8 *)base;
    end = row + length;

    for (x = row; x < end; x++){
        if (col >= 0 && col < SCREEN_WIDTH && x >= 0 && x < SCREEN_HEIGHT)
		*(b + x * 80 + (col >> 3)) |= 1 << (7 - (col & 7));
    }
}
  