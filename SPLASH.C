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
#define PLAYER_X 249
#define PLAYER_Y 156
#define PLAYER_W 149
#define PLAYER_H 24

#define QUIT_X   280
#define QUIT_Y   216
#define QUIT_W   78
#define QUIT_H   24

#define LEFT_MOUSE_BUTTON 0x02

void draw_mouse_cursor(UINT32 *base, int x, int y) {
    plot_16bit_bitmap((UINT16 *)base, x, y, MOUSE_CURSOR, 16);
}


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

/* returns 1 if point is inside rectangle, 0 otherwise */
int point_in_rect(int px, int py, int rx, int ry, int rw, int rh) {
    return (px >= rx && px < (rx + rw) &&
            py >= ry && py < (ry + rh));
}

/* 
returns 1 only when the left mouse button is newly pressed bit 1 = left button
*/
int left_click_pressed(void) {
    static UINT8 prev_buttons = 0;
    UINT8 curr_buttons = get_mouse_buttons();
    int clicked = 0;

    if ((prev_buttons & LEFT_MOUSE_BUTTON) == 0 &&
        (curr_buttons & LEFT_MOUSE_BUTTON) != 0) {
        clicked = 1;
    }

    prev_buttons = curr_buttons;
    return clicked;
}

/* reads mouse position and click to navigate menu */
void menu_loop_mouse(int *menuOpt, int *enter) {
    int mx = get_mouse_x();
    int my = get_mouse_y();

    *enter = 0;

    /* hover changes selection */
    if (point_in_rect(mx, my, PLAYER_X, PLAYER_Y, PLAYER_W, PLAYER_H)) {
        *menuOpt = 1;
    }
    else if (point_in_rect(mx, my, QUIT_X, QUIT_Y, QUIT_W, QUIT_H)) {
        *menuOpt = 0;
    }

    /* click activates option under mouse */
    if (left_click_pressed()) {
        if (point_in_rect(mx, my, PLAYER_X, PLAYER_Y, PLAYER_W, PLAYER_H)) {
            *menuOpt = 1;
            *enter = 1;
        }
        else if (point_in_rect(mx, my, QUIT_X, QUIT_Y, QUIT_W, QUIT_H)) {
            *menuOpt = 0;
            *enter = 1;
        }
    }
}

/* toggles one pixel using XOR in Atari ST mono framebuffer */
void xor_pixel(UINT32 *base, int row, int col) {
	UINT8 *screen = (UINT8 *)base;
	long offset;
	UINT8 mask;

	if (row < 0 || row >= SCREEN_HEIGHT || col < 0 || col >= SCREEN_WIDTH) {
		return;
	}

	offset = (long)row * 80L + (col >> 3);
	mask = (UINT8)(1 << (7 - (col & 7)));
	screen[offset] ^= mask;
}

/* XOR draw of 16x16 mouse cursor */
void xor_mouse_cursor(UINT32 *base, int x, int y) {
	int row, col;

	for (row = 0; row < 16; row++) {
		UINT16 bits = MOUSE_CURSOR[row];

		for (col = 0; col < 16; col++) {
			if (bits & (1 << (15 - col))) {
				xor_pixel(base, y + row, x + col);
			}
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
	int game;
	int mouseX;
	int mouseY;
	int oldMouseX;
	int oldMouseY;
	UINT32 *base = (UINT32 *)get_video_base();
	
	clear_screen(base);
	draw_title();
	draw_menu_options();
	
	quit = 0;
	menuOpt = 1;
	lastMenuOpt = -1;
	enter = 0;
    game = 0;
	oldMouseX = get_mouse_x();
	oldMouseY = get_mouse_y();

	/* clamp mouse to screen boundries */
	if (oldMouseX < 0) {
		oldMouseX = 0;
	}
	if (oldMouseX > 624) {
		oldMouseX = 624;
	}
	if (oldMouseY < 0) {
		oldMouseY = 0;
	} 
	if (oldMouseY > 384) {
		oldMouseY = 384;
	}
	
	/* draw initial selection */
	select_menu_option_player();
	draw_menu_options();

	/* draw initial cursor */
	xor_mouse_cursor(base, oldMouseX, oldMouseY);
	
	while (!quit){
		menu_loop_mouse(&menuOpt,&enter);
		
		if (menuOpt == 0 && enter == 1) {
			quit = 1;
		}
		
		else if (menuOpt == 1 && enter == 1){
			game = 1;
			quit = 1;
		}
		
		if (menuOpt != lastMenuOpt) {
			xor_mouse_cursor(base, oldMouseX, oldMouseY);
			
			clear_region(base, 216, 280, 24, 80);
			clear_region(base, 156, 245, 24, 150);
			
			if (menuOpt == 1) {
				select_menu_option_player();
			}
			
			else if (menuOpt == 0) {
				select_menu_option_quit();
			}
		
			draw_menu_options();

			lastMenuOpt = menuOpt;

			xor_mouse_cursor(base, oldMouseX, oldMouseY);
		}
		
		
		
		mouseX = get_mouse_x();
		mouseY = get_mouse_y();

		/* clamp mouse to screen boundries */
		if (mouseX < 0) {
			mouseX = 0;
		}
		if (mouseX > 624) {
			mouseX = 624;
		}
		if (mouseY < 0) {
			mouseY = 0;
		} 
		if (mouseY > 384) {
			mouseY = 384;
		}
	
		
		/* erase old cursor */
		if (mouseX != oldMouseX || mouseY != oldMouseY) {
			xor_mouse_cursor(base, oldMouseX, oldMouseY); /* erase old */
			xor_mouse_cursor(base, mouseX, mouseY);       /* draw new */

			oldMouseX = mouseX;
			oldMouseY = mouseY;
		}
		
	}
	xor_mouse_cursor(base, oldMouseX, oldMouseY);
	if (game == 1) {
		return 1;
	}
	return 0;
}
