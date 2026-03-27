#ifndef SPLASH_H
#define SPLASH_H

/* * Purpose: Displays the splash screen and handles menu input.
 * Returns: 1 for 1-Player, 2 for 2-Player, 0 for Quit.
 */
int show_splash_screen();                           /* [cite: 96, 97, 103] */

/* Purpose: Draws the rectangular menu buttons on the screen */
void draw_menu_options();                           /* [cite: 100] */

#endif