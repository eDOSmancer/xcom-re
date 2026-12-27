/*
 * Routines of scroll_view.c that game.h does not declare, because nothing in
 * the program calls them.
 */
#ifndef PORT_ISO_H
#define PORT_ISO_H

extern void clear_view_top(int rows); /* @000155ec */
extern void clear_view_bottom(int rows); /* @00015619 */
extern void clear_view_left(int columns); /* @00015652 */

#endif
