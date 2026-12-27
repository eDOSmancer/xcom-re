#include "game.h"

#define MIX_BLOCK_BYTES     0x400       /* a mono block: the DMA buffer */
#define STEREO_BLOCK_BYTES  0x200       /* a stereo or surround block */
#define FINISHED            0xffff      /* BufferPlaying: channel done */
#define FINISHED_PRIORITY   0x3e7       /* 999: lower than any sound */
#define SCRAMBLE_XOR        0x80        /* scrambles the buffer */

/*
 * @00048899: mix every sound channel into the DMA buffer for this frame.
 * The buffer is cleared, then each of the NumBuffers channels adds up to
 * one block (MIX_BLOCK_BYTES mono, STEREO_BLOCK_BYTES stereo or surround)
 * from its sample, advancing the sample and its counter. A channel that
 * runs out is marked as finished. The buffer is finally scrambled.
 */
void ProcessAllChannels(void)
{
    /* To, i and Played are not used by the code: their stack slots stay */
    unsigned char *To;
    unsigned char *From;
    int i;
    int j;
    char *cb;
    short v;
    unsigned short left;
    unsigned short right;
    unsigned short Played;

    cb = currentbuffer;
    cb += BuffXor;
    dossetmem(cb, 0, MIX_BLOCK_BYTES);
    if (Stereo == 0) {
        for (j = 0; NumBuffers > j; j++) {
            v = SampleVol[j];
            From = (unsigned char *)Pointers[j];
            if (Counters[j] != 0) {
                if (Counters[j] >= MIX_BLOCK_BYTES) {
                    Counters[j] -= MIX_BLOCK_BYTES;
                    dosaddstring(cb, From, MIX_BLOCK_BYTES, v);
                    Pointers[j] += MIX_BLOCK_BYTES;
                    if (Counters[j] == 0) {
                        BufferPlaying[j] = FINISHED;
                        BufferPriorities[j] = FINISHED_PRIORITY;
                    }
                } else {
                    dosaddstring(cb, From, Counters[j], v);
                    Counters[j] = 0;
                    BufferPlaying[j] = FINISHED;
                    BufferPriorities[j] = FINISHED_PRIORITY;
                }
            }
        }
    } else {
        for (j = 0; NumBuffers > j; j++) {
            left = LeftVols[j];
            right = RightVols[j];
            if (Surround[j] != 0) {
                v = SampleVol[j];
            }
            From = (unsigned char *)Pointers[j];
            if (Counters[j] != 0) {
                if (Counters[j] >= STEREO_BLOCK_BYTES) {
                    Counters[j] -= STEREO_BLOCK_BYTES;
                    if (Surround[j] != 0) {
                        dosaddSurroundstring(cb, From, STEREO_BLOCK_BYTES, v);
                    } else {
                        dosaddstereostring(cb, From, STEREO_BLOCK_BYTES,
                                           left, right);
                    }
                    Pointers[j] += STEREO_BLOCK_BYTES;
                    if (Counters[j] == 0) {
                        BufferPlaying[j] = FINISHED;
                        BufferPriorities[j] = FINISHED_PRIORITY;
                    }
                } else {
                    if (Surround[j] != 0) {
                        dosaddSurroundstring(cb, From, Counters[j] >> 1, v);
                    } else {
                        dosaddstereostring(cb, From, Counters[j] >> 1,
                                           left, right);
                    }
                    Counters[j] = 0;
                    BufferPlaying[j] = FINISHED;
                    BufferPriorities[j] = FINISHED_PRIORITY;
                }
            }
        }
    }
    dosxormem(cb, SCRAMBLE_XOR, MIX_BLOCK_BYTES);
}
