#include "game.h"

/*
 * @00011d41: mix every sound channel into the sound buffer for this
 * frame. The buffer is cleared, then each of the NumBuffers channels adds
 * up to 0x400 bytes (mono) or 0x200 bytes (stereo or surround) from its
 * sample, advancing the sample and its counter. A channel that runs out is
 * marked as finished (BufferPlaying 0xffff, priority 999). The buffer is
 * finally scrambled with xor 0x80. The 0x3e7 is the priority a finished
 * channel gets; the other numbers are block sizes of the original.
 */
void ProcessAllChannels(void)
{
    unsigned char *To; /* not used by the code */
    unsigned char *From;
    int i; /* not used by the code */
    int j;
    char *cb;
    short v;
    unsigned short l;
    unsigned short r;
    unsigned short Played; /* not used by the code */

    cb = currentbuffer;
    cb += BuffXor;
    dossetmem(cb, 0, 0x400);
    if (Stereo == 0) {
        for (j = 0; NumBuffers > j; j++) {
            v = SampleVol[j];
            From = (unsigned char *)Pointers[j];
            if (Counters[j] != 0) {
                if (Counters[j] >= 0x400) {
                    Counters[j] -= 0x400;
                    dosaddstring(cb, From, 0x400, v);
                    Pointers[j] += 0x400;
                    if (Counters[j] == 0) {
                        BufferPlaying[j] = 0xffff;
                        BufferPriorities[j] = 0x3e7;
                    }
                } else {
                    dosaddstring(cb, From, Counters[j], v);
                    Counters[j] = 0;
                    BufferPlaying[j] = 0xffff;
                    BufferPriorities[j] = 0x3e7;
                }
            }
        }
    } else {
        for (j = 0; NumBuffers > j; j++) {
            l = LeftVols[j];
            r = RightVols[j];
            if (Surround[j] != 0) {
                v = SampleVol[j];
            }
            From = (unsigned char *)Pointers[j];
            if (Counters[j] != 0) {
                if (Counters[j] >= 0x200) {
                    Counters[j] -= 0x200;
                    if (Surround[j] != 0) {
                        dosaddSurroundstring(cb, From, 0x200, v);
                    } else {
                        dosaddstereostring(cb, From, 0x200, l, r);
                    }
                    Pointers[j] += 0x200;
                    if (Counters[j] == 0) {
                        BufferPlaying[j] = 0xffff;
                        BufferPriorities[j] = 0x3e7;
                    }
                } else {
                    if (Surround[j] != 0) {
                        dosaddSurroundstring(cb, From, Counters[j] >> 1, v);
                    } else {
                        dosaddstereostring(cb, From, Counters[j] >> 1, l, r);
                    }
                    Counters[j] = 0;
                    BufferPlaying[j] = 0xffff;
                    BufferPriorities[j] = 0x3e7;
                }
            }
        }
    }
    dosxormem(cb, 0x80, 0x400);
}
