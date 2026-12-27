#include <stdio.h>
#include <conio.h>
#include "game.h"

/*
 * @00010a61: show the IFF picture in the file name. It is read into sg,
 * drawn with its palette and faded in at ratein. The picture waits
 * seconds * 0x46 VblCount steps, or until a key is pressed (that sets
 * Quit), then it fades out to the palette table at rateout.
 */
void ShowIff(char *name, unsigned char *sg, signed char ratein,
             signed char seconds, signed char rateout)
{
    unsigned char *pal;
    unsigned short v;

    fp = fopen(name, ReadMode);
    if (fp != NULL) {
        fread(sg, 1, 0xfde8, fp); /* 0xfde8: byte count read, 65000 */
        fclose(fp);
        BlackPal();
        pal = Iff2Scr(sg);
        if (pal != NULL) {
            ShiftPal(pal);
            FadeIn(pal, ratein);
            SetPal(pal);
            VblCount = 0;
            /* 0x46: factor from seconds to VblCount steps */
            v = seconds * 0x46;
            do {
                if (kbhit()) {
                    getch();
                    Quit = 1;
                    break;
                }
            } while (VblCount < v);
            FadeOut((unsigned char *)paltable, rateout);
        }
    }
}
