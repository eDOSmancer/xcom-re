#include <malloc.h>
#include "game.h"

/*
 * @00011230: load the intro's sound effects from sample3.cat. For each
 * effect the sample is read into its own buffer in blocks of 20000 bytes,
 * and each block is passed to ReduceSample(). Effects whose buffer cannot
 * be allocated are skipped.
 */
void LoadSamples(void)
{
    int fp;
    int i;
    unsigned long L;
    unsigned long pp;

    fp = DosOpen("sound\\sample3.cat", "rb");
    if (fp != 0) {
        for (i = 0; EffectsInCatFile > i; i++) {
            DosSeek(fp, Offs[i] + 3, 0);
            IntroSampleBuffers[i] = _nmalloc(Lens[i]);
            if (IntroSampleBuffers[i] != NULL) {
                pp = (unsigned long)IntroSampleBuffers[i];
                L = Lens[i];
                do {
                    if (L > 0x4e20) {
                        DosRead((void *)pp, 0x4e20, fp);
                        ReduceSample((void *)pp, 0x4e20);
                        pp += 0x4e20;
                        L -= 0x4e20;
                    } else {
                        DosRead((void *)pp, L, fp);
                        ReduceSample((void *)pp, (unsigned short)L);
                        L = 0;
                    }
                } while (L != 0);
            }
        }
        DosClose(fp);
    }
}
