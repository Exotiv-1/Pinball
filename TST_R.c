#include "raster.h"
#include "TST_R.h"
#include <stdio.h>
#include <osbind.h>

int main()
{
    run_all_tests();
    return 0;
}
/* -------------------------------------------------------------------------- */
/* MASTER TEST RUNNERS                                                        */
/* -------------------------------------------------------------------------- */
void plost_pixel_tests(){

    UINT32 *base32 = Physbase();
    fill_screen(UINT32 *base,0);
    plot_pixel_test_corners();
    Cnecin(); 
    fill_screen(UINT32 *base,0);
    plot_pixel_test_cross();
    Cnecin(); 
}
void plot_line_tests()
{
    plot_horizontal_line_test();
    plot_vertical_line_test();
    plot_line_test_angles();
}

void plot_text_tests()
{
    plot_character_test();
    plot_string_test();
}

void plot_rectangle_tests()
{
    plot_rectangle_test_growing();
    plot_rectangle_test_moving();
}

void plot_square_tests()
{
    plot_square_test_concentric();
}

void plot_triangle_tests()
{
    plot_triangle_test_directions();
    Cnecin(); /* Added pause since this specific test lacks one */
    
    plot_triangle_test_growing(0); /* Testing direction 0 */
}

void clr_region_tests()
{
    clr_region_test_all_rows();
    
    /* Passed arbitrary values for the specific rectangle test */
    clr_region_test_rectangle(100, 100, 200, 200); 
    
    clr_region_test_every_width();
    clr_region_test_every_col_row();
}

void run_all_tests()
{
    /* Note: "plost" kept as spelled in your original code */
    plost_pixel_tests(); 
    plot_line_tests();
    plot_text_tests();
    plot_rectangle_tests();
    plot_square_tests();
    plot_triangle_tests();
    clr_region_tests();
}
/* -------------------------------------------------------------------------- */
/* PIXEL TESTS                                 */
/* -------------------------------------------------------------------------- */


void plot_pixel_test_corners()
{
    UINT8 *base8 = (UINT8 *)Physbase();
    
    /* Plot pixels in exact corners to test boundaries */
    plot_pixel(base8, 0, 0);                 /* Top Left */
    plot_pixel(base8, 0, 639);               /* Top Right */
    plot_pixel(base8, 399, 0);               /* Bottom Left */
    plot_pixel(base8, 399, 639);             /* Bottom Right */
}

void plot_pixel_test_cross()
{
    UINT8 *base8 = (UINT8 *)Physbase();
    int i;
    
    /* Draw a diagonal cross to test coordinate precision */
    for(i = 0; i < 400; i++)
    {
        plot_pixel(base8, i, i);           /* Top-Left to Bottom-Right */
        plot_pixel(base8, i, 639 - i);     /* Top-Right to Bottom-Left */
    }
}

/* -------------------------------------------------------------------------- */
/* LINE TESTS                         */
/* -------------------------------------------------------------------------- */

void plot_horizontal_line_test()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Draw a staircase of horizontal lines */
    for(i = 0; i < 400; i += 20) {
        plot_horizontal_line(base32, i, i, 100);
    }
    Cnecin();
}

void plot_vertical_line_test()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Draw a staircase of vertical lines */
    for(i = 0; i < 640; i += 32) {
        plot_vertical_line(base32, i/2, i, 100);
    }
    Cnecin();
}

void plot_line_test_angles()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Draw a starburst pattern from the center to test Bresenham logic */
    /* Center is 200 (row), 320 (col) */
    for(i = 0; i < 640; i += 40) {
        plot_line(base32, 200, 320, 0, i);     /* Top edge */
        plot_line(base32, 200, 320, 399, i);   /* Bottom edge */
    }
    for(i = 0; i < 400; i += 40) {
        plot_line(base32, 200, 320, i, 0);     /* Left edge */
        plot_line(base32, 200, 320, i, 639);   /* Right edge */
    }
    Cnecin();
}

/* -------------------------------------------------------------------------- */
/* TEXT TESTS                          */
/* -------------------------------------------------------------------------- */

void plot_character_test()
{
    UINT8 *base8 = (UINT8 *)Physbase();
    
    disable_cursor();
    fill_screen((UINT32*)base8, 0);

    /* Plot some basic characters to verify font lookup */
    plot_character(base8, 100, 100, 'A');
    plot_character(base8, 100, 110, 'B');
    plot_character(base8, 100, 120, 'C');
    plot_character(base8, 100, 130, '1');
    plot_character(base8, 100, 140, '2');
    plot_character(base8, 100, 150, '3');
    Cnecin();
}

void plot_string_test()
{
    UINT8 *base8 = (UINT8 *)Physbase();
    
    disable_cursor();
    fill_screen((UINT32*)base8, 0);

    /* Plot full strings */
    plot_string(base8, 200, 200, "HELLO WORLD!");
    plot_string(base8, 220, 200, "TESTING RASTER LIBRARY");
    Cnecin();
}

/* -------------------------------------------------------------------------- */
/* RECTANGLE TESTS                               */
/* -------------------------------------------------------------------------- */

void plot_rectangle_test_growing()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();

    /* Expands a rectangle from the center */
    for (i = 10; i <= 100; i += 5) {
        fill_screen(base32, 0); /* Clear to White (0) */
        
        /* Draw centered rectangle */
        plot_rectangle(base32, 200 - i, 320 - i, i * 2, i * 2);
        
        Cnecin(); /* Wait for key */
    }
}

void plot_rectangle_test_moving()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Moves a rectangle across the screen */
    for (i = 0; i < 500; i += 10) {
        /* Note: In a real game loop you would clear the old rect here.
           For this test, we just leave trails to see the path. */
        plot_rectangle(base32, 100, i, 50, 100); 
    }
    Cnecin();
}

/* -------------------------------------------------------------------------- */
/* SQUARE TESTS                                */
/* -------------------------------------------------------------------------- */

void plot_square_test_concentric()
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Draw concentric squares (boxes inside boxes) */
    for (i = 10; i < 190; i += 10) {
        plot_square(base32, 200 - i, 320 - i, i * 2);
    }
    Cnecin();
}

/* -------------------------------------------------------------------------- */
/* TRIANGLE TESTS                               */
/* -------------------------------------------------------------------------- */

void plot_triangle_test_directions()
{
    UINT32 *base32 = Physbase();
    
    disable_cursor();
    fill_screen(base32, 0);

    /* Draw 4 triangles, one in each quadrant, testing all 4 directions */

    /* 0: Top-Left (Grows Right & Down) -> Place in Top-Left Quadrant */
    plot_triangle(base32, 50, 50, 100, 100, 0);

    /* 1: Top-Right (Grows Left & Down) -> Place in Top-Right Quadrant */
    plot_triangle(base32, 50, 550, 100, 100, 1);

    /* 2: Bottom-Left (Shrinks Going Down) -> Place in Bottom-Left Quadrant */
    plot_triangle(base32, 250, 50, 100, 100, 2);

    /* 3: Bottom-Right (Shrinks Going Down) -> Place in Bottom-Right Quadrant */
    plot_triangle(base32, 250, 550, 100, 100, 3);
}

void plot_triangle_test_growing(UINT8 direction)
{
    UINT32 *base32 = Physbase();
    int i;
    
    disable_cursor();

    /* Grow a triangle to verify base/height logic */
    for (i = 10; i < 200; i += 10) {
        fill_screen(base32, 0);
        plot_triangle(base32, 100, 320, i, i, direction);
        Cnecin();
    }
}


/* -------------------------------------------------------------------------- */
/* CLEAR REGION TESTS                       */
/* -------------------------------------------------------------------------- */

void clr_region_test_all_rows()
{
    UINT32 *base32 = Physbase();
    int i; 
    disable_cursor();
   
    for (i = 0 ; i <= 400; i++) {
        fill_screen(base32, -1); /* Set screen to all black (all 1s) */
        Cnecin();                /* Wait for key press */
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

/* HELPER FUNCTIONS */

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