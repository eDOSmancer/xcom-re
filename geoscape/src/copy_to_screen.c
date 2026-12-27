#include "game.h"

/*
 * @00010180: copies screen buffer `from` onto screen 0. edx is saved and
 * restored by the original, so it is not a parameter.
 */
void copy_to_screen(int from)
{
    copy_screen(from, 0);
}


/* @00010190: does nothing; a bare return. */
void do_nothing(void)
{
}
