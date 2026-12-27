#include <conio.h>
#include <string.h>
#include "game.h"

/* Magic word of an Autodesk FLI file, in FLIheader.Magic. */
#define FLI_MAGIC 0xaf11

/*
 * @000102e4: play the FLI file Name, which is looked up after DriveName,
 * for LoopCount loops, one frame per DrawFrame() call. TempPal and Buffer
 * become the palette and screen buffers of the fade code. A key press
 * (read by getch) or Quit ends the playback. After the last loop the
 * screen fades out, if OutFade is set. FI, FO and FH are not used by the
 * code; the fade and hold values are the globals.
 */
void Draw_Fli(char *Name, void *Buffer, void *TempPal, short FI, short FO,
              short FH)
{
    short i;
    short j; /* not used by the code */
    short outer;
    short y; /* not used by the code */
    short tempspeed; /* not used by the code */
    char FileName[30];
    signed char c;

    strcpy(FileName, DriveName);
    strcat(FileName, Name);
    FliCount++;
    Quit = 0;
    Palsegoff = TempPal;
    FirstFrame = 1;
    Buffsegoff = Buffer;
    for (outer = 0; outer < LoopCount; outer++) {
        FrameCount = 0;
        fp = fopen(FileName, ReadMode);
        if (fp != NULL) {
            fread(&FLIheader, 1, sizeof(FLIheader), fp);
            if (FLIheader.Magic == FLI_MAGIC) {
                VblCount = 0;
                if (Jiffies != 0) {
                    FLIheader.Speed = Jiffies;
                }
                for (i = 0; i < FLIheader.Frames; i++) {
                    DrawFrame();
                    if (kbhit() != 0) {
                        c = getch();
                        Quit = 1;
                        inp(0x3c8);
                    }
                    InFade = 0;
                    if (Quit != 0) {
                        break;
                    }
                    DoFx();
                    FrameCount++;
                }
            }
            fclose(fp);
        }
        if (Quit != 0) {
            return;
        }
    }
    if (fp != NULL) {
        if (FrameHold != 0) {
            VblCount = 0;
            while (VblCount < FrameHold * 70) {
                ; /* VOID */
            }
        }
        if (OutFade != 0) {
            FadeOut(tmppal, OutFade);
        }
    }
}
