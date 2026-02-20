#include <osbind.h>

#include "TYPES.H"
#include "raster.h"
#include "BITMAPS.H"

void test_plot_bitmap_8(UINT32 *base32);
void test_plot_bitmap_16(UINT32 *base32);
void test_plot_bitmap_32(UINT32 *base32);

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


void test_plot_bitmap_32(UINT32 *base32) {
    UINT32 *base = (UINT32 *)base32;
    
    /*Perfectly aligned, shift = 0*/
    plot_bitmap_32(base, 300, 320, WB25_BITMAP, 32);

    /* not aligned, shift = 27*/
    plot_bitmap_32(base, 300, 347, WB25_BITMAP, 32);

    /* top left corner*/
    plot_bitmap_32(base, 30, 0, WB25_BITMAP, 32);

    /* should draw first 16 pixels, then the rest clip off the right side, no warp around*/
    plot_bitmap_32(base, 50, 624, WB25_BITMAP, 32);

    /* should draw nothing, since off screen */
    plot_bitmap_32(base, 200, 640, WB25_BITMAP, 32);


}

void test_plot_bitmap_16(UINT32 *base32) {
    UINT16 *base16 = (UINT16 *)base32;
    
    /*Perfectly aligned, shift = 0*/
    plot_bitmap_16(base16, 200, 320, HOLLOW, 16);

    /* not aligned, shift = 11*/
    plot_bitmap_16(base16, 200, 347, HOLLOW, 16);

    /* top left corner*/
    plot_bitmap_16(base16, 10, 0, HOLLOW, 16);

    /* should draw first 8 pixels, then the rest clip off the right side, no warp around*/
    plot_bitmap_16(base16, 100, 632, HOLLOW, 16);

    /* should draw nothing, since off screen */
    plot_bitmap_16(base16, 200, 640, HOLLOW, 16);


}



void test_plot_bitmap_8(UINT32 *base32) {
    UINT8 *base8 = (UINT8 *)base32;
    
    clear_screen(base32);

    /*Perfectly aligned, shift = 0*/
    plot_bitmap_8(base8, 100, 320, BALL_BITMAP, 8);

    /* not aligned, shift = 3*/
    plot_bitmap_8(base8, 100, 347, BALL_BITMAP, 8);

    /* top left corner*/
    plot_bitmap_8(base8, 0, 0, BALL_BITMAP, 8);

    /* should draw first 4 pixels, then the rest clip off the right side, no warp around*/
    plot_bitmap_8(base8, 200, 636, BALL_BITMAP, 8);

    /* should draw nothing, since off screen */
    plot_bitmap_8(base8, 200, 640, BALL_BITMAP, 8);

}


int main() {
    UINT32 *base32 = (UINT32 *)Physbase();

    test_plot_bitmap_8(base32);
    test_plot_bitmap_16(base32);
    test_plot_bitmap_32(base32);


    return 0;
}



