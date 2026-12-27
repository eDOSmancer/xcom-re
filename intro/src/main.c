#include <malloc.h>
#include <string.h>
#include "game.h"

#define FLIC_BUFFER_BYTES   0xffdc  /* 65500 bytes for the frames */
#define PALETTE_BYTES       0x300   /* 256 entries of red, green, blue */
#define TIMER_RATE          0x214a  /* timer divisor: about 140 Hz */
#define VIDEO_MODE_13H      0x13    /* 320 x 200, 256 colours */
#define BIOS_VIDEO          0x10    /* video services interrupt */
#define DRAW_DEFAULT        2       /* fades and hold for Draw_Fli */

/*
 * @0001004a: the program entry. With a drive name on the command line
 * it is kept in DriveName. Sets video mode 13h, starts the sound and the
 * timer, then plays each entry of FliEntries in turn until "END": IFF
 * pictures (.lbm) through ShowIff, FLI animations (.fli) through Draw_Fli.
 * The extension is the text after the last '.' of the name. Quit stops
 * the list. Entries of the table hold the fades, the hold, the loop count,
 * the tune (-1: none) and the jiffies of each file.
 */
int main(short argc, char **argv)
{
    short i;
    short s;
    FILE *f;
    FILE *fp;
    signed char ext[4];

    if (argc == 2) {
        strcpy(DriveName, argv[1]);
    } else {
        strcpy(DriveName, "");
    }
    SoundPointer = 0;
    FlicSeg = _nmalloc(FLIC_BUFFER_BYTES);
    if (FlicSeg != NULL) {
        paltable = _nmalloc(PALETTE_BYTES);
        if (paltable != NULL) {
            regs.x.eax = VIDEO_MODE_13H;
            int386(BIOS_VIDEO, &regs, &regs);
            SoundInit();
            InstallTimerInterrupt((void *)FlicTimerRoutine, TIMER_RATE);
            for (i = 0; stricmp(FliEntries[i].Name, "END") != 0; i++) {
                for (s = 0; s < strlen(FliEntries[i].Name); s++) {
                    if (FliEntries[i].Name[s] == '.') {
                        break;
                    }
                }
                strcpy(ext, &FliEntries[i].Name[s + 1]);
                InFade = FliEntries[i].FadeIn;
                OutFade = FliEntries[i].FadeOut;
                FrameHold = FliEntries[i].FrameHold;
                LoopCount = FliEntries[i].LoopCount;
                Jiffies = FliEntries[i].Jiffy;
                if (FliEntries[i].Tune > -1) {
                    StartTune(FliEntries[i].Tune);
                }
                if (LoopCount == 0) {
                    LoopCount++;
                }
                if (stricmp(ext, "lbm") == 0) {
                    ShowIff(FliEntries[i].Name, FlicSeg, InFade,
                            FrameHold, OutFade);
                } else if (stricmp(ext, "fli") == 0) {
                    Draw_Fli(FliEntries[i].Name, FlicSeg, paltable,
                             DRAW_DEFAULT, DRAW_DEFAULT, DRAW_DEFAULT);
                }
                if (Quit != 0) {
                    BlackScreen();
                    break;
                }
            }
            RemoveTimerInterrupt();
            _nfree(paltable);
            SoundShutDown();
        }
        _nfree(FlicSeg);
    }
}
