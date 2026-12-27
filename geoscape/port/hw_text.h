/*
 * Primitives of the text and surface routines: the video BIOS.
 */
#ifndef PORT_HW_TEXT_H
#define PORT_HW_TEXT_H


/* BIOS function 0 of int 10h: set the video mode (3 = 80x25 text) */
void bios_set_video_mode(int mode);
#pragma aux bios_set_video_mode = "int 10h" parm [eax] modify [eax];

#endif
