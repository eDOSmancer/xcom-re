#include "game.h"

#define TUNE_BASE       0x80    /* sound numbers from 128 on are tunes */
#define CARD_SILENT     3       /* Config->Card value: no sound output */
#define PAN_MAX         0x140   /* 320, the last screen column */
#define PAN_SURROUND    0x80    /* flag bit of a pan position */
#define PAN_MASK        0x7f    /* the pan position without the flag */
#define VOL_MAX         8       /* largest left or right volume */
#define SAMPLE_HEADER   0x2c    /* 44 bytes at the start of each sample */

/*
 * @0004927f: start the sound effect `id` at screen column `x` (0 to 320)
 * with level `vol`. Ids from TUNE_BASE on are tunes and go to load_tune.
 * Returns 0 when nothing can be played, 1 when the sound is not needed or
 * a tune was started. The original overwrites `vol` with 128 before it is
 * used, so the value passed in does not matter, and PanVals[8] lies one
 * past the end of its table (it reads the 0 in LeftVals[0]).
 * The ordinary path ends without a return value: the original returns what
 * its result slot holds, and no caller uses it. L, Age, q, fp and pp are
 * not used; the debugging information of INTRO names them in the same
 * routine, StartFx, and they take their place in the frame here too.
 * This file is built with Watcom 10.0, as the registers here show.
 */
int play_sound(short id, short vol, short x)
{
    unsigned long L;
    int k;
    int Age;
    int q;
    short fp;
    unsigned long pp;

    if (id >= TUNE_BASE) {
        load_tune(id - TUNE_BASE);
        return 1;
    }
    if (Config->Card == CARD_SILENT) {
        return 0;
    }
    id = SoundFilter(id);
    if (id == -1) {
        return 0;
    }
    if (x > PAN_MAX) {
        x = PAN_MAX;
    }
    if (x < 0) {
        x = 0;
    }
    x = PanTab[x >> 5];
    vol = TUNE_BASE;
    if (Config->Card == CARD_SILENT) {
        return 0;
    }
    if (id >= EffectsInCatFile) {
        return 1;
    }
    if (load_sample(id) == -1) {
        return 1;
    }
    for (k = 0; k < MaxSoundBuffers; k++) {
        SampleAge[k]++;
    }
    SampleVol[sample_buffer] = PanVals[vol >> 4];
    if (Stereo != 0) {
        if ((x & PAN_SURROUND) != 0) {
            x &= PAN_MASK;
            Surround[sample_buffer] = 1;
        } else {
            Surround[sample_buffer] = 0;
        }
        LeftVols[sample_buffer] =
            LeftVals[x] + SampleVol[sample_buffer];
        RightVols[sample_buffer] =
            RightVals[x] + SampleVol[sample_buffer];
        if (LeftVols[sample_buffer] > VOL_MAX) {
            LeftVols[sample_buffer] = VOL_MAX;
        }
        if (RightVols[sample_buffer] > VOL_MAX) {
            RightVols[sample_buffer] = VOL_MAX;
        }
    }
    SamplePlaying[sample_buffer] = id;
    Pointers[sample_buffer] = sample_buffers[sample_slot] + SAMPLE_HEADER;
    Counters[sample_buffer] =
        buffer_length[sample_slot] - SAMPLE_HEADER;
}
