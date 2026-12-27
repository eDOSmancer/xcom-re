#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define SCREEN_BYTES 0xfa00 /* 320 * 200 pixels */
#define PALETTE_COLOURS 0x100

/*
 * @00044f00: read the volume from mvol.dat (0x80 when there is no such
 * file), switch to mode 13h, make video memory screen 0 and a new buffer
 * screen 1, load the palette from UFOGRAPH/moc1.LBM in the program's
 * directory (colour 255 is set to black), and start the mouse. The program
 * ends when there is no memory for the buffer or no mouse.
 */
void setup_battle_screens(void)
{
    char path[44]; /* directory name plus the file name */
    FILE *file;
    short mouse;
    unsigned char *palette = battle_palette;

    file = fopen("mvol.dat", "rb");
    if (file != NULL) {
        fread(&master_volume, 4, 1, file);
        fclose(file);
    } else {
        master_volume = 0x80;
    }
    set_video_mode_13h();
    screen_buffers[0] = video_memory;
    set_screen_buffer(0, screen_buffers[0]);
    screen = _nmalloc(SCREEN_BYTES);
    if (screen == NULL) {
        printf("couldn't allocate shadow_screen");
        exit(0);
    }
    screen_buffers[1] = screen;
    set_screen_buffer(1, screen_buffers[1]);
    strcpy(path, dir_arg);
    strcat(path, "UFOGRAPH/moc1.LBM");
    load_ilbm_palette(palette, path);
    palette[0x2fd] = 0;
    palette[0x2fe] = 0;
    palette[0x2ff] = 0;
    set_palette_range(palette, 0, PALETTE_COLOURS);
    DAT_0008cb18 = DAT_00074b00;
    mouse = start_mouse(&mouse_init_setup, (int)DAT_00074b00);
    redraw_mouse_cursor();
    if (mouse != 1) {
        stop_timer_and_cursor();
        call_with_low_word(1);
        set_text_mode();
        exit(0);
    }
}
