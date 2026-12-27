#include <string.h>
#include "game.h"

/*
 * @000485bd: load tune number `tune` from the .cat file of the music card
 * in Config (0 adlib, 1 roland, 2 and 3 gm) into the Music buffer, then
 * give it to the driver. Returns 1 when done, 0 when the file or the
 * card is not usable. The index entries of the file are 8 bytes each.
 */
int load_tune(int tune)
{
    unsigned short handle;
    char path[52];

    if (Music != NULL) {
        strcpy(path, "sound\\");
        StopTune();
        SetMasterVolume(master_volume);
        switch (Config->MusicCard) {
        case 0:
            strcat(path, "adlib.cat");
            break;
        case 1:
            strcat(path, "roland.cat");
            break;
        case 2:
        case 3:
            strcat(path, "gm.cat");
            break;
        default:
            return 0;
        }
        handle = DosOpen(path, "rb");
        if (handle != 0) {
            DosSeek(handle, tune * 8, 0);
            DosRead(&tune_offset, 4, handle);
            DosRead(&load_length, 4, handle);
            if (load_length == 0) {
                return 0;
            }
            DosSeek(handle, tune_offset, 0);
            DosRead(&tune_header_skip, 1, handle);
            DosSeek(handle, tune_header_skip, 1);
            DosRead(Music, load_length, handle);
            DosClose(handle);
            Regs.edx = RealPtr(Music);
            Regs.eax = 0x104;
            callreal(&Regs);
            return 1;
        }
    }
    return 0;
}
