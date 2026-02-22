#ifndef TST_R_H
#define TST_R_H

#include "raster.h" 

/* CONSTANTS */
#define BYTES_PER_SCREEN 8000

/* FUNCTION PROTOTYPES */
void plost_pixel_tests();

/* System & Helper Functions */
void disable_cursor();
void fill_screen(UINT32 *base, UINT32 pattern);

/* TEST FUNCTIONS */

/* MASTER TEST RUNNERS                                                        */
void run_all_tests();
void plost_pixel_tests();
void plot_line_tests();
void plot_text_tests();
void plot_rectangle_tests();
void plot_square_tests();
void plot_triangle_tests();
void clr_region_tests();

/* Clear Region Tests */
void clr_region_test_every_col_row();
void clr_region_test_every_width();
void clr_region_test_rectangle(UINT16 row, UINT16 col, UINT16 length, UINT16 width);
void clr_region_test_all_rows();

/* Plot Pixel Tests */
void plot_pixel_test_corners();
void plot_pixel_test_cross();

/* Line Tests (NEW) */
void plot_horizontal_line_test();
void plot_vertical_line_test();
void plot_line_test_angles();

/* Plot Rectangle Tests */
void plot_rectangle_test_growing();
void plot_rectangle_test_moving();

/* Plot Square Tests */
void plot_square_test_concentric();

/* Plot Triangle Tests */
void plot_triangle_test_directions();
void plot_triangle_test_growing(UINT8 direction);

/* Text Tests (NEW) */
void plot_character_test();
void plot_string_test();

#endif