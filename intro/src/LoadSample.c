#include "game.h"

#define SAMPLE_MAX_LEN 0x9c40 /* Len is limited to this many bytes */
#define SAMPLE_CHUNK 0x4e20 /* the file is read and reduced in pieces */

/*
 * @000123f8: pick a buffer for sample Num. Returns -1 when no buffer is
 * free. Otherwise it returns Num at once: the code after that return is
 * still in the program (it reads the sample into SampleBuffers), but it
 * is never reached. Its loop counter i and handle fp are never set.
 */
short LoadSample(int Num)
{
    int i;
    int fp;
    unsigned long L;
    unsigned long pp;

    Priority = Priorities[Num];
    BufferPointer = GetLowerPriority(Priority);
    if (BufferPointer == -1) {
        return -1;
    }
    BufferPriorities[BufferPointer] = Priority;
    return Num;
    for (; NumBuffers > i; i++) {
        if (BufferPlaying[i] == SamplePointer) {
            Counters[i] = 0;
        }
    }
    SamplePriorities[SamplePointer] = Priority;
    Len = Lens[Num];
    if (Len > SAMPLE_MAX_LEN) {
        Len = SAMPLE_MAX_LEN;
    }
    pp = (unsigned long)SampleBuffers[SamplePointer];
    L = Len;
    do {
        if (L > SAMPLE_CHUNK) {
            DosRead((void *)pp, SAMPLE_CHUNK, fp);
            ReduceSample((void *)pp, SAMPLE_CHUNK);
            pp += SAMPLE_CHUNK;
            L -= SAMPLE_CHUNK;
        } else {
            DosRead((void *)pp, L, fp);
            ReduceSample((void *)pp, (unsigned short)L);
            L = 0;
        }
    } while (L != 0);
    DosClose(fp);
    SampleLength[SamplePointer] = Len;
    SampleResident[SamplePointer] = Num;
    BufferPlaying[BufferPointer] = SamplePointer;
    return SamplePointer;
}
