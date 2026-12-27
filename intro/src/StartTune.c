#include <string.h>
#include "game.h"

/*
 * @00011a65: start tune n of the music file for the sound card in
 * Config. Reads the tune's offset and length from the file's index, loads
 * the tune into Music and hands its real-mode address to the driver.
 * Returns 1 if the tune started, 0 otherwise.
 */
int StartTune(int n)
{
    unsigned short fp;
    char File[50];

    if (Music != NULL) {
        strcpy(File, "sound\\");
        StopTune();
        SetMasterVolume(100);
        switch (Config->MusicCard) {
        case 0:
            strcat(File, "adlib.cat");
            break;
        case 1:
            strcat(File, "roland.cat");
            break;
        case 2:
        case 3:
            strcat(File, "gm.cat");
            break;
        default:
            return 0;
        }
        fp = DosOpen(File, "rb");
        if (fp != 0) {
            DosSeek(fp, n * 8, 0);
            DosRead(&Offset, 4, fp);
            DosRead(&Len, 4, fp);
            if (Len == 0) {
                return 0;
            }
            DosSeek(fp, Offset, 0);
            DosRead(&O, 1, fp);
            DosSeek(fp, O, 1);
            DosRead(Music, Len, fp);
            DosClose(fp);
            Regs.edx = RealPtr(Music);
            Regs.eax = 0x104;
            callreal(&Regs);
            return 1;
        }
    }
    return 0;
}
