#ifndef SPLASH_H
#define SPLASH_H
/* * Purpose: Displays the splash screen and handles menu input.
 * Returns: 1 for 1-Player, 2 for 2-Player, 0 for Quit.
 */
int show_splash_screen();                           

/* Purpose: Draws the rectangular menu buttons on the screen */
void draw_menu_options();                           
void disable_cursor();
void draw_title();
void draw_menu_options();
void select_menu_option_player();
void select_menu_option_quit();
void menu_loop(int *menuOpt, int *enter);
int game_start();
#endif