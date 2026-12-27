#include "game.h"

#define TUNE_BASE       0x80    /* sound numbers from 128 up are tunes */
#define CARD_SILENT     3       /* Config->Card value: no sound output */
#define PAN_MAX         0x140   /* 320, the largest pan position */
#define PAN_SURROUND    0x80    /* flag bit of Pan: surround */
#define PAN_MASK        0x7f    /* the pan position without the flag */
#define VOL_MAX         8       /* loudest left or right volume */
#define SAMPLE_HEADER   0x2c    /* 44 bytes at the start of each sample */

/*
 * @000127cf: start sound effect Num in the next free buffer, with the
 * given volume and pan. Sound numbers from TUNE_BASE up start a tune
 * instead, and the function returns 1. Returns 0 when the card is silent
 * or the sound is not played. The original never sets the return value
 * on the normal path: the caller gets whatever is left in that slot.
 * The volume argument is replaced by 128 before use, so the PanVals index
 * is 8, one past the end of PanVals (a bug of the original). The locals
 * fp, pp, L, Age and q are not used by the code; they keep the frame
 * layout of the original. The file is built with Watcom 10.0, as the
 * registers of the volume statements show.
 */
int StartFx(short Num, short Vol, short Pan)
{
    unsigned long L;
    int i;
    int Age;
    int q;
    short fp;
    unsigned long pp;

    if (Num >= TUNE_BASE) {
        StartTune(Num - TUNE_BASE);
        return 1;
    }
    if (Config->Card == CARD_SILENT) {
        return 0;
    }
    Num = SoundFilter(Num);
    if (Num == -1) {
        return 0;
    }
    if (Pan > PAN_MAX) {
        Pan = PAN_MAX;
    }
    if (Pan < 0) {
        Pan = 0;
    }
    Pan = PanTab[Pan >> 5];
    Vol = TUNE_BASE;
    if (Config->Card == CARD_SILENT) {
        return 0;
    }
    if (Num >= EffectsInCatFile) {
        return 1;
    }
    if (LoadSample(Num) == -1) {
        return 1;
    }
    for (i = 0; i < MaxSoundBuffers; i++) {
        SampleAge[i]++;
    }
    SampleVol[BufferPointer] = PanVals[Vol >> 4];
    if (Stereo != 0) {
        if ((Pan & PAN_SURROUND) != 0) {
            Pan &= PAN_MASK;
            Surround[BufferPointer] = 1;
        } else {
            Surround[BufferPointer] = 0;
        }
        LeftVols[BufferPointer] = LeftVals[Pan] + SampleVol[BufferPointer];
        RightVols[BufferPointer] = RightVals[Pan] + SampleVol[BufferPointer];
        if (LeftVols[BufferPointer] > VOL_MAX) {
            LeftVols[BufferPointer] = VOL_MAX;
        }
        if (RightVols[BufferPointer] > VOL_MAX) {
            RightVols[BufferPointer] = VOL_MAX;
        }
    }
    SamplePlaying[BufferPointer] = Num;
    Pointers[BufferPointer] = (char *)IntroSampleBuffers[Num] + SAMPLE_HEADER;
    Counters[BufferPointer] = Lens[Num] - SAMPLE_HEADER;
}
