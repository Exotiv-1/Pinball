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
void clear_region(UINT32 *base, UINT16 row, UINT16 col, UINT16 length, UINT16 width)
{
    UINT32 *start;
    UINT32 *curr;
    
    UINT32 mask;

    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_clear;
    int bits = width;
    
    int NUM_OF_COL;
    int BITS_PER_COL;
    
    NUM_OF_COL = 20;
    BITS_PER_COL = 32;

    /* Calculate starting address */
    start = base + (row * NUM_OF_COL) + (col >> 5);/*(col>>5) = col/32*/


    for(i = 0; i < length; i++) {
        starting_bit = (col & 31);/*col&31 = col%32*/
        curr = start + (i * NUM_OF_COL);
        remaining_width = width;
        
        while(remaining_width > 0) {
            /* DETERMINE BITS TO CLEAR */
            /*if the clear region fits wintin one col*/
            if((BITS_PER_COL - starting_bit) >= remaining_width) {
                bits_to_clear = remaining_width;
            }
            /*clear region does not fit with col*/
            else {
                bits_to_clear = BITS_PER_COL - starting_bit;
            }

            shift_position = (BITS_PER_COL - bits_to_clear) - starting_bit;
            
            if (bits_to_clear == 32) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
                /* 1UL ensures the shift happens in a 32-bit register */
                mask = ((1UL << bits_to_clear) - 1) << shift_position;
            }

            mask = ~mask; /*flip mask to clear*/
            
            *curr = *curr & mask;
            
            remaining_width = remaining_width - bits_to_clear;

            /* DETERMINE HOW TO END LOOP */
            starting_bit = 0;
            curr++;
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
    *(base + row * 80 + (col >> 3)) |= 1 << (7 – (col & 7));
}
}


/*----- Function: plot_rectangle -----

 PURPOSE: Plots a rectangle on the screen given by the top left pixel, and the length and width of the rectangle.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the rectangle
        Length: the lenth (number of rows) in pixels of the rectangle
        Width: the width (number of columns) in pixels of the rectangle

 OUTPUT: None
*/
void plot_rectangle(UINT32 *base, UINT16 row, UINT16 col, UINT16 length, UINT16 width){

    UINT32 *start;
    UINT32 *curr;
    
    UINT32 mask;

    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_clear;
    
    int NUM_OF_COL;
    int BITS_PER_COL;
    
    NUM_OF_COL = 20;
    BITS_PER_COL = 32;

    /* Calculate starting address */
    start = base + (row * NUM_OF_COL) + (col >> 5);/*(col>>5) = col/32*/


    for(i = 0; i < length; i++) {
        starting_bit = (col & 31);/*col&31 = col%32*/
        curr = start + (i * NUM_OF_COL);
        remaining_width = width;
        
        while(remaining_width > 0) {
            /* DETERMINE BITS TO CLEAR */
            /*if the clear region fits wintin one col*/
            if((BITS_PER_COL - starting_bit) >= remaining_width) {
                bits_to_clear = remaining_width;
            }
            /*clear region does not fit with col*/
            else {
                bits_to_clear = BITS_PER_COL - starting_bit;
            }

            shift_position = (BITS_PER_COL - bits_to_clear) - starting_bit;
            
            if (bits_to_clear == 32) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
                /* 1UL ensures the shift happens in a 32-bit register */
             mask = ((1UL << bits_to_clear) - 1) << shift_position;
            }
            
            *curr = *curr | mask;
            
            remaining_width = remaining_width - bits_to_clear;

            /* DETERMINE HOW TO END LOOP */
            starting_bit = 0;
            curr++;
        }
    }
}

/*----- Function: plot_square -----

 PURPOSE: Plots a square on the screen given by the top left pixel, and the length of the sides of the square.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the square
        Side: the lenth of each side, in pixels, of the square

 OUTPUT: None
*/
void plot_square(UINT32 *base, UINT16 row, UINT16 col, UINT16 side){

    UINT32 *start;
    UINT32 *curr;
    
    UINT32 mask;

    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_clear;
    
    int NUM_OF_COL;
    int BITS_PER_COL;
    
    NUM_OF_COL = 20;
    BITS_PER_COL = 32;

    /* Calculate starting address */
    start = base + (row * NUM_OF_COL) + (col >> 5);/*(col>>5) = col/32*/

    for(i = 0; i < length; i++) {
        starting_bit = (col & 31);/*col&31 = col%32*/
        curr = start + (i * NUM_OF_COL);
        remaining_width = width;
        
        while(remaining_width > 0) {
            /* DETERMINE BITS TO CLEAR */
            /*if the clear region fits wintin one col*/
            if((BITS_PER_COL - starting_bit) >= remaining_width) {
                bits_to_clear = remaining_width;
            }
            /*clear region does not fit with col*/
            else {
                bits_to_clear = BITS_PER_COL - starting_bit;
            }

            shift_position = (BITS_PER_COL - bits_to_clear) - starting_bit;

            if (bits_to_clear == 32) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
                /* 1UL ensures the shift happens in a 32-bit register */
             mask = ((1UL << bits_to_clear) - 1) << shift_position;
            }

            *curr = *curr | mask;
            
            remaining_width = remaining_width - bits_to_clear;

            /* DETERMINE HOW TO END LOOP */
            starting_bit = 0;
            curr++;
        }
    }
}

/*----- Function: plot_triangle -----

 PURPOSE: Plots a triangle on the screen given by the coordinate of the 90° angle, the length of the base, the length of the height, and the direction of the triangle.

 INPUT: Address(UINT8*): to the start of the screen
        Position(row,col): the coordinates of the pixel of the 90° angle of the triangle
        Height: the lenth (number of rows) of the height in pixels of the triangle
        Direction: Describes where the coordinate is relative to the rest of the triangle
              0 - Coordinate is the top left point of the triangle
              1 - Coordinate is the top right point of the triangle
              2 - Coordinate is the bottom left point of the triangle
              3 - Coordinate is the bottom right point of the triangle


 OUTPUT: None
*/

void plot_triangle(UINT32 *base32, UINT16 row, UINT16 col, UINT16 base, UINT16 height, UINT8 direction){
        

    UINT32 *start;
    UINT32 *curr;
    UINT32 mask;
    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_set;
    int current_width;      /* DECLARE THIS */
    int current_col;        /* DECLARE THIS */
    int NUM_OF_COL;
    int BITS_PER_COL;
    int bits_to_clear;
    
    NUM_OF_COL = 20;
    BITS_PER_COL = 32;
    
    start = base32 + (row * NUM_OF_COL) + (current_col >> 5);/*(col>>5) = col/32*/


    /* Draw triangle row by row */
    for(i = 0; i < height; i++) 
    {
        /* Calculate width and column for this row */
        if(direction == 0) /* Top-left: grows right and down */
        {
            current_width = ((i + 1) * base) / height;
            current_col = col;
        }
        else if(direction == 1) /* Top-right: grows left and down */
        {
            current_width = ((i + 1) * base) / height;
            current_col = col - current_width + 1;
        }
        else if(direction == 2) /* Bottom-left: shrinks going down */
        {
            current_width = ((height - i) * base) / height;
            current_col = col;
        }
        else if(direction == 3) /* Bottom-right: shrinks going down (FIX: was 4) */
        {
            current_width = ((height - i) * base) / height;
            current_col = col - current_width + 1;
        }
        else
        {
            return; /* Invalid direction */
        }
        

        
        /* Draw this row */
        
        start = base32 + (row * NUM_OF_COL) + (current_col >> 5);/*(col>>5) = col/32*/
        starting_bit = (current_col & 31);/*col&31 = col%32*/
        curr = start + (i * NUM_OF_COL);
        remaining_width = current_width;
        
        while(remaining_width > 0) {
            /* DETERMINE BITS TO CLEAR */
            /*if the clear region fits wintin one col*/
            if((BITS_PER_COL - starting_bit) >= remaining_width) {
                bits_to_clear = remaining_width;
            }
            /*clear region does not fit with col*/
            else {
                bits_to_clear = BITS_PER_COL - starting_bit;
            }

            shift_position = (BITS_PER_COL - bits_to_clear) - starting_bit;
            

            if (bits_to_clear == 32) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
                /* 1UL ensures the shift happens in a 32-bit register */
             mask = ((1UL << bits_to_clear) - 1) << shift_position;
            }
                 
            /*code from stack over flow*/
            
            *curr = *curr | mask;
            
            remaining_width = remaining_width - bits_to_clear;

            /* DETERMINE HOW TO END LOOP */
            starting_bit = 0;
            curr++;
        }
    }


}