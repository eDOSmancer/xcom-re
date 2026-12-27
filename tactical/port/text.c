/* flags: -4r -oaxet -s */
#include <string.h>
#include "game.h"
#include "hw_text.h"
#include "text.h"

/*
 * The screen and text routines of the game in C: the original is a module in
 * assembly (0x126a6 to 0x13a6a in GEOSCAPE.EXE, the same code in
 * TACTICAL.EXE). Pictures are 320 bytes wide; a surface names a part of a
 * buffer by its slot in surface_table.
 */

#define SCREEN          ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   200
#define SCREEN_BYTES    (SCREEN_WIDTH * SCREEN_HEIGHT)
#define TEXT_MODE       3               /* 80x25 text */


/*
 * @00012901: does nothing (it saves and restores the registers). Dead: no
 * routine calls it.
 */
void do_nothing_screen(void)
{
}


/* @00012f2c: copy the work screen to the screen. Dead: nothing calls it. */
void show_work_screen(void)
{
    memcpy(SCREEN, work_screen, SCREEN_BYTES);
}


/* @00012f54: fill the work screen with colour 0 */
void clear_work_screen(void)
{
    memset(work_screen, 0, SCREEN_BYTES);
}
