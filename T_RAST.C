/*
File Name: T_RAST.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Test driver for verifying raster library implementation

============================ Compiling Steps =========================
1. Place all files somewhere in Steem 'D:' 
2. In Gulam, swap to the directory where the files are placed
3. Type: make t_rast
4. To run, type t_rast.tos
5. Press any key to switch to the next test
7. Type: make clean to remove old compiled files before compiling again.
*/

#include <osbind.h>
#include <stdio.h>
#include "TYPES.H"
#include "raster.h"
#include "BITMAPS.H"

void test_plot_8bit_bitmap(UINT32 *base32);
void test_plot_16bit_bitmap(UINT32 *base32);
void test_plot_32bit_bitmap(UINT32 *base32);
void test_plot_lines();
void test_plot_shapes(UINT32 *base32);
void test_plot_text(UINT32 *base32);
void test_plot_rectangle();
void test_plot_square();
void test_plot_triangle();

const UINT8 BALL_BITMAP[8] = {
    0x00,
    0x00,
    0x3C,
    0x3C,
    0x3C,
    0x3C,
    0x00,
    0x00
};

const UINT16 HOLLOW[16] = {
    0xFFFF,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0x8001,
    0xFFFF
};

const UINT32 WB25_BITMAP[32] = { /* white bumper with 25*/
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x000FE000,
    0x00301800,
    0x00400400,
    0x00800200,
    0x01000100,
    0x02000080,
    0x04000040,
    0x04000040,
    0x08000020,
    0x080CE020,
    0x08028020,
    0x0804E020,
    0x08082020,
    0x080EE020,
    0x08000020,
    0x04000040,
    0x04000040,
    0x02000080,
    0x01000100,
    0x00800200,
    0x00400400,
    0x00301800,
    0x000FE000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000
}; 


void test_plot_32bit_bitmap(UINT32 *base32) {
  
    /*Perfectly aligned, shift = 0*/
    plot_32bit_bitmap(base32, 300, 320, WB25_BITMAP, 32);

    /* not aligned, shift = 27*/
    plot_32bit_bitmap(base32, 300, 347, WB25_BITMAP, 32);

    /* top left corner*/
    plot_32bit_bitmap(base32, 30, 0, WB25_BITMAP, 32);

    /* should draw first 16 pixels, then the rest clip off the right side, no warp around*/
    plot_32bit_bitmap(base32, 50, 624, WB25_BITMAP, 32);

    /* should draw nothing, since off screen */
    plot_32bit_bitmap(base32, 200, 640, WB25_BITMAP, 32);


}

void test_plot_16bit_bitmap(UINT32 *base32) {
    UINT16 *base16 = (UINT16 *)base32;
    
    /*Perfectly aligned, shift = 0*/
    plot_16bit_bitmap(base16, 200, 320, HOLLOW, 16);

    /* not aligned, shift = 11*/
    plot_16bit_bitmap(base16, 200, 347, HOLLOW, 16);

    /* top left corner*/
    plot_16bit_bitmap(base16, 10, 0, HOLLOW, 16);

    /* should draw first 8 pixels, then the rest clip off the right side, no warp around*/
    plot_16bit_bitmap(base16, 100, 632, HOLLOW, 16);

    /* should draw nothing, since off screen */
    plot_16bit_bitmap(base16, 200, 640, HOLLOW, 16);


}



void test_plot_8bit_bitmap(UINT32 *base32) {
    UINT8 *base8 = (UINT8 *)base32;
    
    /*Perfectly aligned, shift = 0*/
    plot_8bit_bitmap(base8, 100, 320, BALL_BITMAP, 8);

    /* not aligned, shift = 3*/
    plot_8bit_bitmap(base8, 100, 347, BALL_BITMAP, 8);

    /* top left corner*/
    plot_8bit_bitmap(base8, 0, 0, BALL_BITMAP, 8);

    /* should draw first 4 pixels, then the rest clip off the right side, no warp around*/
    plot_8bit_bitmap(base8, 200, 636, BALL_BITMAP, 8);

    /* should draw nothing, since off screen */
    plot_8bit_bitmap(base8, 200, 640, BALL_BITMAP, 8);

}

void test_plot_lines() {
    int i;
    int j;
    UINT32 *base32 = (UINT32 *)Physbase();
    UINT8 *base8 = (UINT8 *)Physbase();


    plot_horizontal_line(base32, 50, 100, 300);
    plot_horizontal_line(base32, 200, 400, 300);
    Cnecin();
    clear_screen(base32);


    plot_string(base8, 100, 50, "to begin vertical line test, press enter");
    Cnecin();
    clear_screen(base32);

    plot_vertical_line(base32, 100, 50, 200);
    plot_vertical_line(base32, 200, 300, 300);
    Cnecin();
    clear_screen(base32);

    plot_string(base8, 100, 50, "to begin plot line test, press enter");
    Cnecin();
    
    for(i = 0; i < 650; i += 200){
        for(j = 0; j < 400; j += 100){
        clear_screen(base32);
        plot_line(base32, 200,320 ,j,i);
        Cnecin();
    }
}

}

void test_plot_shapes(UINT32 *base32) {
    plot_rectangle(base32, 50, 50, 100, 150);

    plot_square(base32, 50, 300, 100);

    plot_triangle(base32, 200, 100, 50, 50, 0);
    plot_triangle(base32, 200, 250, 50, 50, 1);
    plot_triangle(base32, 200, 350, 50, 50, 2);
    plot_triangle(base32, 200, 500, 50, 50, 3);
    
}

void test_plot_text(UINT32 *base32) {
    UINT8 *base8 = (UINT8 *)base32;
    plot_character(base8, 50, 50, 'P');
    plot_character(base8, 50, 60, 'I');
    plot_character(base8, 50, 70, 'N');
    plot_character(base8, 50, 80, 'B');
    plot_character(base8, 50, 90, 'A');
    plot_character(base8, 50, 100, 'L');
    plot_character(base8, 50, 110, 'L');

    plot_string(base8, 100, 50, "Hello, world!");
    plot_string(base8, 150, 50, "581987187108-123-118-5117171"); /*random numbers*/
}

void test_clear_region(UINT32 *base32) {

    plot_rectangle(base32, 100, 100, 200, 300);
    Cnecin();
    clear_region(base32, 150, 150, 100, 200);
}


void test_plot_rectangle(){
    int i;
    UINT32 *base32 = (UINT32 *)Physbase();
    UINT8 *base8 = (UINT8 *)Physbase();
    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin rectangle col test, press enter");
    Cnecin();

    for(i = 0; i < 640; i += 50){
        clear_screen(base32);
        plot_rectangle(base32, 200, i, 50, 100);
        Cnecin();
    }
    
    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin rectangle row test, press enter");
    Cnecin();
    clear_screen(base32);

    for(i = 0; i < 400; i += 50){
        clear_screen(base32);
        plot_rectangle(base32,i,320 , 100, 50);
        Cnecin();
    }

}

void test_plot_square(){
    int i;
    UINT32 *base32 = (UINT32 *)Physbase();
    UINT8 *base8 = (UINT8 *)Physbase();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin square size test, press enter");
    Cnecin();
    clear_screen(base32);

    for(i = 0; i < 400; i += 50){
        int row = 200 - (i / 2);
        int col = 320 - (i / 2);

        clear_screen(base32);
        plot_square(base32, row, col, i);
        Cnecin();
    }
}

void test_plot_triangle(){
        int i;
    UINT32 *base32 = (UINT32 *)Physbase();
    UINT8 *base8 = (UINT8 *)Physbase();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin triangle size test, press enter");
    Cnecin();
    clear_screen(base32);

    for(i = 0; i < 4; i++){
        clear_screen(base32);
        plot_triangle(base32, 200, 320, 100, 100, i);
        Cnecin();
    }
    
    
    for(i=100; i<700; i+=100){
        clear_screen(base32);
        plot_triangle(base32, 200, i, 100, 100, 2);
        Cnecin();
    }


}


int main() {

    UINT32 *base32 = (UINT32 *)Physbase();
    UINT8 *base8 = (UINT8 *)Physbase();
    

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin text test, press enter");
    Cnecin();
    /* text tests*/
    clear_screen(base32);
    test_plot_text(base32);
    Cnecin();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin Bitmap tests, press enter");
    Cnecin();
    /*Bitmap tests*/
    clear_screen(base32);
    test_plot_8bit_bitmap(base32);
    test_plot_16bit_bitmap(base32);
    test_plot_32bit_bitmap(base32);
    Cnecin();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin lines test, press enter");
    Cnecin();

    /*lines test*/
    clear_screen(base32);
    test_plot_lines();
    Cnecin();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin shapes tests press enter");
    Cnecin();
    
    /*shapes tests*/
    clear_screen(base32);
    test_plot_shapes(base32);
    Cnecin();

    clear_screen(base32);
    test_plot_square();
    test_plot_rectangle();
    test_plot_triangle();
    Cnecin();

    clear_screen(base32);
    plot_string(base8, 100, 50, "to begin clear region test, press enter");
    Cnecin();
    /* clear region tests*/
    clear_screen(base32);
    test_clear_region(base32);
    Cnecin();

    clear_screen(base32); 

    return 0;
}

