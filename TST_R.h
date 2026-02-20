#ifndef TST_R_H
#define TST_R_H

#include "raster.h" 

/* CONSTANTS */
#define BYTES_PER_SCREEN 8000

/* FUNCTION PROTOTYPES */

/* System & Helper Functions */
void disable_cursor();
void fill_screen(UINT32 *base, UINT32 pattern);

/* TEST FUNCTIONS */

/* Clear Region Tests */
void clr_region_test_every_col_row();
void clr_region_test_every_width();
void clr_region_test_rectangle(UINT16 row, UINT16 col, UINT16 length, UINT16 width);
void clr_region_test_all_rows();

/* Plot Pixel Tests */
void plot_pixel_test_corners();
void plot_pixel_test_cross();

/* Plot Rectangle Tests */
void plot_rectangle_test_growing();
void plot_rectangle_test_moving();

/* Plot Square Tests */
void plot_square_test_concentric();

/* Plot Triangle Tests */
void plot_triangle_test_directions();
void plot_triangle_test_growing(UINT8 direction);

#endif