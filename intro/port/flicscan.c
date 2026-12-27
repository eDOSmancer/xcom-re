/* flags: -4r -ox -s -ms */
#include <string.h>
#include "game.h"
#include "hw.h"

/*
 * The FLI chunk decoders of INTRO.EXE in C. The original is a module in
 * assembly (0x10ed0 to 0x1105c).
 */

#define SCREEN          ((unsigned char *)0xa0000)
#define SCREEN_WIDTH    320
#define SCREEN_HEIGHT   200
#define DAC_INDEX       0x3c8           /* palette: colour to write next */
#define DAC_DATA        0x3c9           /* then its red, green and blue */
#define COLOURS         256

/*
 * @00010ed0: draw a line-compressed chunk: first line, number of lines, then
 * for each line a number of packets. A packet skips some pixels, then copies
 * count bytes, or repeats one byte -count times.
 */
void ScanLine(unsigned char *data, int width)
{
    unsigned char *line;
    unsigned char *pixel;
    unsigned short lines;
    unsigned char packets;
    signed char count;

    line = SCREEN + *(unsigned short *)data * SCREEN_WIDTH;
    lines = *(unsigned short *)(data + 2);
    data += 4;
    do {
        pixel = line;
        for (packets = *data++; packets != 0; packets--) {
            pixel += *data++;
            count = *data++;
            if (count > 0) {
                memcpy(pixel, data, count);
                pixel += count;
                data += count;
            } else if (count < 0) {
                memset(pixel, *data++, -count);
                pixel -= count;
            }
        }
        line += SCREEN_WIDTH;
    } while (--lines != 0);
}

/* @00010f3c: set all colours to black */
void black_dac(void)
{
    int i;

    outb(DAC_INDEX, 0);
    for (i = 0; i < COLOURS; i++) {
        outb(DAC_DATA, 0);
        outb(DAC_DATA, 0);
        outb(DAC_DATA, 0);
    }
}

/*
 * @00010f54: a palette chunk: number of packets, then for each how many
 * colours to skip, how many follow (0: 256), and those. With a fade in the
 * screen goes black and the colours are kept in paltable for it; otherwise
 * they are shown at once.
 */
void ScanColorMap(unsigned char *data)
{
    unsigned char *target;
    unsigned short packets;
    int colour;
    int count;
    int i;

    packets = *(unsigned short *)data;
    data += 2;
    colour = 0;
    if (InFade != 0) {
        black_dac();
    }
    do {
        colour += *data++;
        count = *data++;
        if (count == 0) {
            count = COLOURS;
        }
        if (InFade != 0) {
            target = (unsigned char *)paltable + colour * 3;
            memcpy(target, data, count * 3);
            data += count * 3;
        } else {
            outb(DAC_INDEX, colour);
            for (i = 0; i < count * 3; i++) {
                outb(DAC_DATA, *data++);
            }
        }
        colour += count;
    } while (--packets != 0);
}

/*
 * @0001100d: draw a whole compressed picture: for each of the 200 lines a
 * number of packets. A packet repeats one byte count times, or copies -count
 * bytes.
 */
void ScanBRun(unsigned char *data, int width)
{
    unsigned char *pixel;
    int line;
    int packets;
    signed char count;

    for (line = 0; line < SCREEN_HEIGHT; line++) {
        pixel = SCREEN + line * SCREEN_WIDTH;
        packets = *data++;
        do {
            count = *data++;
            if (count >= 0) {
                memset(pixel, *data++, count);
                pixel += count;
            } else {
                memcpy(pixel, data, -count);
                pixel -= count;
                data -= count;
            }
        } while (--packets != 0);
    }
}
