#include "raster.h"
#include "font.h"
#include <osbind.h>
#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400
#define VIDEO_BASE_HIGH    ((volatile UINT8 *) 0xFFFF8201)
#define VIDEO_BASE_MID     ((volatile UINT8 *) 0xFFFF8203)

void set_video_base_asm(); /* assembly function declaration*/



/*----- Function: clear_screen -----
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
void clear_region(UINT32 *base, int row, int col, UINT16 length, UINT16 width)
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
    

    int BITS_PER_COL;
    UINT32 LONG_ONE = 1; 
    

    BITS_PER_COL = 32;
    
    if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }
    
	
	if (width > SCREEN_WIDTH - col) { /* prevent wrap around to left of screen */
        width = SCREEN_WIDTH - col; 
    }
    if (length > SCREEN_HEIGHT - row){  /* prevent wrap around to left of screen */
        length = SCREEN_HEIGHT - row; 
    }
    /* Calculate starting address */
    start = base + ((row << 4) + (row << 2)) + (col >> 5);/*(col>>5) = col/32*/


    for(i = 0; i < length; i++) {
        starting_bit = (col & 31);/*col&31 = col%32*/
        curr = start + ((i << 4) + (i << 2));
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
            
            if (bits_to_clear == BITS_PER_COL) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
                /* 1UL ensures the shift happens in a 32-bit register */
                mask = ((LONG_ONE << bits_to_clear) - 1) << shift_position; /*solution for bitmasks from this link https://tinyurl.com/5be5b63z */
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
void plot_pixel(UINT8 *base, int row, int col) {
    if (col >= 0 && col < SCREEN_WIDTH && row >= 0 && row < SCREEN_HEIGHT){
        *(base + (row << 6 ) + (row << 4)  + (col >> 3)) |= 1 << (7 - (col & 7));
    }
}

/*----- Function: plot_horizontal_line -----

 PURPOSE: Plot a hoizontal line on the screen. The horizontal line is specified by the leftmost pixel of the line and the length of the line.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the leftmost pixel of the horizontal line
        Length: the lenth in pixels of the line

 OUTPUT: None
*/
void plot_horizontal_line(UINT32 *base, int row, int col, UINT16 length){
    UINT16 end; /* last column to draw (after clipping) */
	UINT16 x; /* current column being drawn */
    UINT32 ULone = 1; /*Unsigned Long One*/
	
	if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }
    
    end = col + length; /* Compute end column of the line */
	
	if (end > SCREEN_WIDTH) { /* Clip to right edge of screen */
		end = SCREEN_WIDTH;
	}
	
    for (x = col; x < end; x++) { /* Draw pixel-by-pixel across the row */
        *(base + (row << 4) + (row << 2) + (x >> 5)) |= (ULone << (31 - (x & 31)));
		/* 
           Each screen row has 20 UINT32 long words (640 / 32).
           (x >> 5) selects which 32-pixel long word contains x.
           (x & 31) selects which bit inside that long word.
        */
    }
}

/*----- Function: plot_vertical_line -----

 PURPOSE: Plot a hoizontal line on the screen. The vertical line is specified by the topmost pixel of the line and the length of the line.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the topmost pixel of the vertical line
        Length: the lenth in pixels of the line

 OUTPUT: None
*/
void plot_vertical_line(UINT32 *base, int row, int col, UINT16 length){
    UINT16 end; /* last row to draw (after clipping) */
	UINT16 y; /* current row being drawn */
    UINT32 ULone = 1; /*Unsigned Long One*/
	
	if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }
    
    end = row + length; /* Compute end row of the line */
	
	if (end > SCREEN_HEIGHT) { /* Clip to bottom of screen */
		end = SCREEN_HEIGHT;
	}
	
    for (y = row; y < end; y++) { /* Draw pixel-by-pixel down the column */
        *(base + (y << 4) + (y << 2) + (col >> 5)) |= (ULone << (31 - (col & 31)));
		/*
           y * 20 moves to correct screen row.
           (col >> 5) selects which 32-bit long word.
           (col & 31) selects bit inside that long word.
           Column stays constant for vertical line.
        */
    }

}

/*----- Function: plot_line -----

 PURPOSE: Plots a line on the screen between the two given points.

 INPUT: Address(UINT32*): to the start of the screen
        Position(start_row,start_col): the coordinates of the start of the line
        Position(end_row,end_col): the coordinates of the end of the line

 OUTPUT: None
*/
void plot_line(UINT32 *base, int start_row, int start_col, int end_row, int end_col){
	/* Current pixel position */
	int x0;
	int y0;
	/* Target pixel position */
	int x1;
	int y1;
	/* Distance in x and y directions */
	int dstx; /*delta x*/
	int dsty; /*delta y*/
	int sx; /*direction left and right*/
	int sy; /*direction up and down*/
	int err;
	int e2;
	UINT32 ULone = 1; /*Unsigned Long One*/
	
	x0 = start_col;
	x1 = end_col;
	y0 = start_row;
	y1 = end_row;
	
	dstx = x1 - x0;
	if (dstx < 0) { /* Make distances positive (absolute values) */
		dstx = -dstx;
	}
	
	dsty = y1 - y0;
	if (dsty < 0) {
		dsty = -dsty;
	}

	if (x0 < x1) {  /* Determine direction of movement */
		sx = 1;
	}
	else {			/*Left Or Right*/
		sx = -1;
	}
	
	if (y0 < y1) { /*Up Or Down*/
		sy = 1;
	}
	else {
		sy = -1;
	}
	
	/* Decision error used by Bresenham */
	err = dstx - dsty;
	
	while(1) {
		
		if (x0 < 0 || x0 >= SCREEN_WIDTH || y0 < 0 || y0 >= SCREEN_HEIGHT) { /* Stop completely if we leave screen bounds */
			return;
		}

		*(base + (y0 << 4) + (y0 << 2) + (x0 >> 5)) |= (ULone << (31 - (x0 & 31))); /* Set pixel using 32-bit screen memory */
		
		if(x0 == x1 && y0 == y1) { /* If we've reached the end point, stop */
			break;
		}
		
		e2 = err << 1; /* Doubling the current error*/
		
		if (e2 > -dsty) { /* Move horizontally if needed */
			err -= dsty;
			x0 += sx;
		}
		if (e2 < dstx) { /* Move vertically if needed */
			err += dstx;
			y0 += sy;
		}
	}
}

/*----- Function: plot_character -----

 PURPOSE: Plots a single character, as a bitmap from a font table, to the screen.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the character
        ch(char): the character to be written to the screen

 OUTPUT: None
*/
void plot_character(UINT8 *base, int row, int col, char ch){
	UINT16 frow, fcol;
	UINT16 bits;
	UINT16 screen_row, screen_col;
	UINT32 Uone = 1;

    if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }

	/* Only allow printable ASCII characters (space to ~) */
	if (ch < 32 || ch > 126){
		return;
	}
	/* Loop through each row of the 8x8 character bitmap */
	for (frow = 0; frow < 8; frow++){
		bits = font[(ch - 32) * 8 + frow]; /* Get the byte representing this row of the character */
		screen_row = row + frow; /* Compute the screen row where this font row will be drawn */
		
		/* Loop through each bit (pixel) in this font row */
		for (fcol = 0; fcol < 8; fcol++) { 
			if (bits & (Uone << (7 - fcol))) { /* Check if the current bit is set (pixel should be drawn) */
				screen_col = col + fcol; /* Compute actual screen column */
				*(base + (screen_row << 6) + (screen_row << 4) + (screen_col >> 3)) |= 1 << (7 - (screen_col & 7)); /* Set the corresponding pixel on the screen */
			}
		}
	}
}

/*----- Function: plot_string -----

 PURPOSE: Plots a string, as a sequence of bitmaps from a font table, to the screen.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the string
        ch(c-string): the string to be written to the screen

 OUTPUT: None
*/
void plot_string(UINT8 *base, int row, int col, char *ch){
	while (*ch != '\0'){
		plot_character(base, row, col, *ch);
		col += 8;
		ch++;
	}
}

/*----- Function: plot_8bit_bitmap -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT8*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Bitmap(const UINT8*): the starting address of the bitmap to be plotted
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_8bit_bitmap(UINT8 *base, int row, int col, const UINT8 *bitmap, UINT16 height) {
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


/*----- Function: plot_16bit_bitmap -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT16*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Bitmap(const UINT16*): the starting address of the bitmap to be plotted
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_16bit_bitmap(UINT16 *base, int row, int col, const UINT16 *bitmap, UINT16 height) {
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


/*----- Function: plot_32bit_bitmap -----

 PURPOSE: Plots a bitmap to the screen given by the top left pixel of the bitmap and the height of bitmap.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the bitmap
        Bitmap(const UINT32*): the starting address of the bitmap to be plotted
        Height: the lenth (number of rows) of the height in pixels of the bitmap

 OUTPUT: None
*/
void plot_32bit_bitmap(UINT32 *base, int row, int col, const UINT32 *bitmap, UINT16 height) {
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



/*----- Function: plot_rectangle -----

 PURPOSE: Plots a rectangle on the screen given by the top left pixel, and the length and width of the rectangle.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the top left pixel of the rectangle
        Length: the lenth (number of rows) in pixels of the rectangle
        Width: the width (number of columns) in pixels of the rectangle

 OUTPUT: None
*/
void plot_rectangle(UINT32 *base, int row, int col, UINT16 length, UINT16 width){

    UINT32 *start;
    UINT32 *curr;
    
    UINT32 mask;
    UINT32 LONG_ONE = 1; 

    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_clear;
    

    int BITS_PER_COL;
    

    BITS_PER_COL = 32;

            
    if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }
	
	if (width > SCREEN_WIDTH - col) { /* prevent wrap around to left of screen */
        width = SCREEN_WIDTH - col; 
    }
    if (length > SCREEN_HEIGHT - row){  /* prevent wrap around to bottom of screen */
        length = SCREEN_HEIGHT - row; 
    }
    /* Calculate starting address */
    start = base + ((row << 4) + (row << 2)) + (col >> 5);/*(col>>5) = col/32*/


    for(i = 0; i < length; i++) {
        starting_bit = (col & 31);/*col&31 = col%32*/
        curr = start + ((i << 4) + (i << 2));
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
            
            if (bits_to_clear == BITS_PER_COL) {/*added due to bug in c*/
                mask = 0xFFFFFFFFUL;
            } else {
             mask = ((LONG_ONE << bits_to_clear) - 1) << shift_position; /*solution for bitmasks from this link https://tinyurl.com/5be5b63z */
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
void plot_square(UINT32 *base, int row, int col, UINT16 side){
    plot_rectangle(base, row, col, side, side);
}

/*----- Function: plot_triangle -----

 PURPOSE: Plots a triangle on the screen given by the coordinate of the 90° angle, the length of the base, the length of the height, and the direction of the triangle.

 INPUT: Address(UINT32*): to the start of the screen
        Position(row,col): the coordinates of the pixel of the 90° angle of the triangle
        Height: the lenth (number of rows) of the height in pixels of the triangle
        Direction: Describes where the coordinate is relative to the rest of the triangle
              0 - Coordinate is the top left point of the triangle
              1 - Coordinate is the top right point of the triangle
              2 - Coordinate is the bottom left point of the triangle
              3 - Coordinate is the bottom right point of the triangle


 OUTPUT: None
*/

void plot_triangle(UINT32 *base, int row, int col, UINT16 triangle_base, UINT16 height, UINT8 direction){
        

    UINT32 *start;
    UINT32 *curr;
    UINT32 mask;
    int shift_position;
    int i;
    int remaining_width;
    int starting_bit;
    int bits_to_set;
    int current_width;      
    int current_col;        
    int BITS_PER_COL;
    int bits_to_clear;
    UINT32 LONG_ONE = 1; 
    

    BITS_PER_COL = 32;
        
    if (row >= SCREEN_HEIGHT || col >= SCREEN_WIDTH || row < 0 || col < 0) { /* Reject if starting point is outside screen */
        return;
    }

    /* Draw triangle row by row */
    for(i = 0; i < height; i++) 
    {
        /* Calculate width and column for this row */
        if(direction == 0) /* Top-left: grows right and down */
        {
            current_width = ((i + 1) * triangle_base) / height;
            current_col = col;
        }
        else if(direction == 1) /* Top-right: grows left and down */
        {
            current_width = ((i + 1) * triangle_base) / height;
            current_col = col - current_width + 1;
        }
        else if(direction == 2) /* Bottom-left: shrinks going down */
        {
            current_width = ((height - i) * triangle_base) / height;
            current_col = col;
        }
        else if(direction == 3) /* Bottom-right: shrinks going down */
        {
            current_width = ((height - i) * triangle_base) / height;
            current_col = col - current_width + 1;
        }
        else
        {
            return; /* Invalid direction */
        }
        
        /* Clip to screen bounds */
        if (current_col < 0) {
            current_width = current_width + current_col; /* Reduce width by amount off left edge */
            current_col = 0;
        }
        
        if (current_col + current_width > SCREEN_WIDTH) {
            current_width = SCREEN_WIDTH - current_col; /* Clip to right edge */
        }
        
        /* Draw this row only if on screen */
        if (current_col < SCREEN_WIDTH && current_width > 0) {
            start = base + ((row << 4) + (row << 2)) + (current_col >> 5);/*(col>>5) = col/32*/
            starting_bit = (current_col & 31);/*col&31 = col%32*/
            curr = start + ((i << 4) + (i << 2));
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
            

            if (bits_to_clear == BITS_PER_COL) {
                mask = 0xFFFFFFFFUL;
            } else {
               
             mask = ((LONG_ONE << bits_to_clear) - 1) << shift_position; /*solution for bitmasks from this link https://tinyurl.com/5be5b63z */
            }
                             
            *curr = *curr | mask;
            
            remaining_width = remaining_width - bits_to_clear;

            /* DETERMINE HOW TO END LOOP */
            starting_bit = 0;
            curr++;
        }
        }
    }


}


/*----- Function: get_video_base -----

 PURPOSE: Returns the current frame buffer start address.

 INPUT: None

 OUTPUT: Address(UINT16*): pointer to the current frame buffer start address
       
*/
UINT16 *get_video_base() {
    UINT32 address;
    long old_ssp = Super(0);
    address = ((UINT32)(*VIDEO_BASE_HIGH) << 16 | (UINT32)(*VIDEO_BASE_MID) << 8);
    Super(old_ssp);
    return (UINT16 *)address;
}

/*----- Function: set_video_base -----

 PURPOSE: Changes the frame buffer start address used by the video hardware.

 INPUT: Address(UINT16*): pointer to the new frame buffer start address

 OUTPUT: None

*/
void set_video_base(UINT16 *base) {
    long old_ssp = Super(0);
    set_video_base_asm(base);
    Super(old_ssp);
}

