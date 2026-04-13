/*
File Name: SPLASH.C
Team Members: Abdul Mohammad, Paras Pundir, Thomas Gochnia

Implements the functions for displaying and interacting with the splash screen

*/

#include <osbind.h>
#include <stdio.h>
#include "raster.h"
#include "SPLASH.H"
#include "BITMAPS.H"
#include "INPUT.H"

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 400


/* draws the PINBALL title on the screen using 32-bit bitmaps*/
void draw_title() {
	int row = 50;
	int col = 196;
	UINT32 *base = (UINT32 *)get_video_base();
	plot_32bit_bitmap(base, row, col, BMP32_P, 32);
	plot_32bit_bitmap(base, row, col + 36, BMP32_I, 32);
	plot_32bit_bitmap(base, row, col + 72, BMP32_N, 32);
	plot_32bit_bitmap(base, row, col + 108, BMP32_B, 32);
	plot_32bit_bitmap(base, row, col + 144, BMP32_A, 32);
	plot_32bit_bitmap(base, row, col + 180, BMP32_L, 32);
	plot_32bit_bitmap(base, row, col + 216, BMP32_L, 32);
}

/* draws the 1 Player and QUIT menu options */
void draw_menu_options() {
	UINT16 *base = (UINT16 *)get_video_base();
	
    /* 1 PLAYER */
	plot_16bit_bitmap(base, 160, 253, BMP_P, 16);
	plot_16bit_bitmap(base, 160, 271, BMP_L, 16);
	plot_16bit_bitmap(base, 160, 289, BMP_A, 16);
	plot_16bit_bitmap(base, 160, 307, BMP_Y, 16);
	plot_16bit_bitmap(base, 160, 325, BMP_E, 16);
	plot_16bit_bitmap(base, 160, 343, BMP_R, 16);
	plot_16bit_bitmap(base, 160, 361, BMP_SPACE, 16);
	plot_16bit_bitmap(base, 160, 378, BMP_1, 16);
	
	/* QUIT */
	plot_16bit_bitmap(base, 220, 284, BMP_Q, 16);
	plot_16bit_bitmap(base, 220, 302, BMP_U, 16);
	plot_16bit_bitmap(base, 220, 320, BMP_I, 16);
	plot_16bit_bitmap(base, 220, 338, BMP_T, 16);
}

/* Draws a hollow rectangle around 1 Player option to indicate it is selected */
void select_menu_option_player () {
	int posx = 156; 
    int posy = 245;
    
	UINT32 *base = (UINT32 *)get_video_base();
	UINT16 length = 24;
    UINT16 width = 150;
	
	plot_rectangle(base, posx, posy, length, width);
	clear_region(base, posx + 2, posy + 2, length - 4UL, width - 4UL);
}

/* Draws a hollow rectangle around QUIT option to indicate it is selected */
void select_menu_option_quit() {
	int posx = 216; 
    int posy = 280;
    
	UINT32 *base = (UINT32 *)get_video_base();
	UINT16 length = 24;
    UINT16 width = 80;
	
	plot_rectangle(base, posx, posy, length, width);
	clear_region(base, posx + 2, posy + 2, length - 4UL, width - 4UL);
}

/* reads keyboard input to navigate the menu or make a selection */
void menu_loop(int *menuOpt, int *enter) {
	char key;
	
	if (has_input()){
		key = get_input();
		
		if (key  == 'w') {
			*menuOpt = 1;

		} else if (key == 's') {
			*menuOpt = 0;

		} else if (key == '\r') {
			*enter = 1;
		}
	}
}


/*
Purpose: 
    Displays the splash screen and handles menu input.

Returns: 
    1 if the user chooses to play, 0 for Quit.

Assumptions/Limitations: 
    Assuming 1-Player is the default selected option

 */
int show_splash_screen() {
	int menuOpt;
	int quit;
	int enter;
	int lastMenuOpt;
	int test;
	int game;
	UINT32 *base = (UINT32 *)get_video_base();
	
	disable_cursor();
	clear_screen(base);
	draw_title();
	draw_menu_options();
	
	quit = 0;
	menuOpt = 1;
	lastMenuOpt = -1;
	enter = 0;
    game = 0;
	
	while (!quit){
		menu_loop(&menuOpt,&enter);
		
		if (menuOpt == 0 && enter == 1) {
			quit = 1;
		}
		
		else if (menuOpt == 1 && enter == 1){
			game = 1;
			quit = 1;
		}
		
		if (menuOpt != lastMenuOpt) {
			clear_region(base, 216, 280, 24, 80);
			clear_region(base, 156, 245, 24, 150);
			
			if (menuOpt == 1) {
				select_menu_option_player();
				draw_menu_options();
			}
			
			else if (menuOpt == 0) {
				select_menu_option_quit();
				draw_menu_options();
			}
			
			draw_menu_options();
			lastMenuOpt = menuOpt;
		}
	}
	if (game == 1) {
		return 1;
	}
	return 0;
}