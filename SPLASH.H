/*
File Name: SPLASH.H
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Declares the functions for displaying and interacting with the splash screen

*/
#ifndef SPLASH_H
#define SPLASH_H
/*
Purpose: 
    Displays the splash screen and handles menu input.

Returns: 
    1 if the user chooses to play, 0 for Quit.

Assumptions/Limitations: Assuming 1-Player is the default selected option

 */
int show_splash_screen();    

int left_click_pressed(void);

int point_in_rect(int px, int py, int rx, int ry, int rw, int rh);

void xor_pixel(UINT32 *base, int row, int col);

void xor_mouse_cursor(UINT32 *base, int x, int y);

/* draws the 1 Player and QUIT menu options */
void draw_menu_options();  

/* draws the PINBALL title on the screen using 32-bit bitmaps*/
void draw_title();  

/* Draws a hollow rectangle around 1 Player option to indicate it is selected */
void select_menu_option_player();

/* Draws a hollow rectangle around QUIT option to indicate it is selected */
void select_menu_option_quit();

/* reads mouse position and input to navigate the menu or make a selection */
void menu_loop_mouse(int *menuOpt, int *enter);

/* implemented in PINBALL.C */
void disable_cursor();

#endif