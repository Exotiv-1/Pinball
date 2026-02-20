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


/*----- Function: plot_bitmap_8 -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT16*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_bitmap_8(UINT8 *base, UINT16 row, UINT16 col, const UINT8 *bitmap, UINT16 height) {
    int i;
    UINT8 shift;
    UINT8 *target_byte;

    /* find the pixels needed to shift right to match x coordinate*/
    shift = col & 7;

    for (i = 0; i < height; i++) {

        /* checks if the drawing is going off the top or bottom of the screen*/
        if ((row + i) >= 0 && (row + i) < 400) {
            
            /* find the memory address for this row */
            target_byte = base + (((row + i) << 6) + ((row + i) << 4)) + (col >> 3);
                                /* (row + i) * 64*/  /*(row + i) * 16*/  /* col / 8*/

            /* draws only if the first byte is on the screen*/
            if (col >= 0 && col < 640) {
                /*draw the first half of the image that fits into the current byte*/
                *target_byte |= (bitmap[i] >> shift);
            }

            /* draws only if it is not the very last byte of the row */
            if (shift > 0 && (col >> 3) < 79 ) {
                *(target_byte + 1) |= (bitmap[i] << (8 - shift)); /*the image is not aligned, draws the leftover pixels into the byte on the right*/
            }
        
        }
    }
}


/*----- Function: plot_bitmap_16 -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT16*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_bitmap_16(UINT16 *base, UINT16 row, UINT16 col, const UINT16 *bitmap, UINT16 height) {
    int i;
    UINT16 shift;
    UINT16 *target_word;

    /* find the pixels needed to shift right to match x coordinate*/
    shift = col & 15;

    for (i = 0; i < height; i++) {

        /* checks if the drawing is going off the top or bottom of the screen*/
        if ((row + i) >= 0 && (row + i) < 400) {
            
            /* find the memory address for this row */
            target_word = base + (((row + i) << 5) + ((row + i) << 3)) + (col >> 4);
                                /* (row + i) * 32*/  /*(row + i) * 8*/  /* col / 16*/

            /* draws only if the first word is on the screen*/
            if (col >= 0 && col < 640) {
                /*draw the first half of the image, that fits, into the current word*/
                *target_word |= (bitmap[i] >> shift);
            }

            /* draws only if it is not the very last word of the row */
            if (shift > 0 && (col >> 4) < 39 ) {
                *(target_word + 1) |= (bitmap[i] << (16 - shift)); /*the image is not aligned, draws the leftover pixels into the word on the right*/
            }
        
        }
    }
}


/*----- Function: plot_bitmap_32 -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_bitmap_32(UINT32 *base, UINT16 row, UINT16 col, const UINT32 *bitmap, UINT16 height) {
    int i;
    UINT32 shift;
    UINT32 *target_longword;

    /* find the pixels needed to shift right to match x coordinate*/
    shift = col & 31;

    for (i = 0; i < height; i++) {

        /* checks if the drawing is going off the top or bottom of the screen*/
        if ((row + i) >= 0 && (row + i) < 400) {
            
            /* find the memory address for this row */
            target_longword = base + (((row + i) << 4) + ((row + i) << 2)) + (col >> 5);
                                /* (row + i) * 16*/  /*(row + i) * 4*/  /* col / 32*/

            /* draws only if the first longword is on the screen*/
            if (col >= 0 && col < 640) {
                /*draw the first half of the image, that fits, into the current longword*/
                *target_longword |= (bitmap[i] >> shift);
            }

            /* draws only if it is not the very last longword of the row */
            if (shift > 0 && (col >> 5) < 19 ) {
                *(target_longword + 1) |= (bitmap[i] << (32 - shift)); /*the image is not aligned, draws the leftover pixels into the longword on the right*/
            }
        
        }
    }
}
