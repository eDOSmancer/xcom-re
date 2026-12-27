/* music.c: the game's AdLib music driver, and the chip it plays on */
#ifndef NATIVE_MUSIC_H
#define NATIVE_MUSIC_H

/* call numbers of the driver, given by the game in eax */
enum { MUSIC_START = 0x100, MUSIC_END = 0x101, MUSIC_TICK = 0x103, MUSIC_PLAY = 0x104, MUSIC_VOLUME = 0x106,
       MUSIC_STOP = 0x108, MUSIC_FADE = 0x109, MUSIC_RATE = 0x10d };

/* the driver file (AMUSIC.COM of SOUND/DRIVERS.CAT) has the tables of notes and drums; 0: not that file */
int music_load(const unsigned char *driver, unsigned bytes);
void music_call(int number, int value, const unsigned char *tune);
extern void (*music_write)(int reg, int value);         /* where the chip's registers go */

#endif
