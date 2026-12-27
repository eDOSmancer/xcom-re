#include "game.h"

#define SAMPLE_HEADER 3 /* bytes before the first sample in the file */
#define SAMPLE_CHUNK 20000 /* read and reduce this much at a time */
#define SAMPLE_MAX 40000 /* longest sample loaded */

/*
 * @00048f4e: make sample id resident: pick a buffer for it, then if it is not
 * loaded already, find a slot and read it from sound\sample.cat, reduced in
 * chunks. Returns the slot, or -1 if there is no buffer or slot, or the file
 * cannot be opened.
 */
short load_sample(int id)
{
    int i;
    int handle;
    unsigned int remaining;
    char *dest;

    load_priority = sample_priority[id];
    sample_buffer = GetLowerPriority(load_priority);
    if (sample_buffer == -1) {
        return -1;
    }
    BufferPriorities[sample_buffer] = load_priority;
    sample_slot = LookForResident(id);
    if (sample_slot == -1) {
        handle = DosOpen("sound\\sample.cat", "rb");
        if (handle != 0) {
            DosSeek(handle, sample_offset[id] + SAMPLE_HEADER, 0);
            sample_slot = FindSampleSlot();
            if (sample_slot == -1) {
                DosClose(handle);
                return -1;
            }
            for (i = 0; i < NumBuffers; i++) {
                if (BufferPlaying[i] == sample_slot) {
                    Counters[i] = 0;
                }
            }
            buffer_priority[sample_slot] = load_priority;
            load_length = sample_length[id];
            if (load_length > SAMPLE_MAX) {
                load_length = SAMPLE_MAX;
            }
            dest = sample_buffers[sample_slot];
            remaining = load_length;
            do {
                if (remaining > SAMPLE_CHUNK) {
                    DosRead(dest, SAMPLE_CHUNK, handle);
                    ReduceSample(dest, SAMPLE_CHUNK);
                    dest += SAMPLE_CHUNK;
                    remaining -= SAMPLE_CHUNK;
                } else {
                    DosRead(dest, remaining, handle);
                    ReduceSample(dest, (unsigned short)remaining);
                    remaining = 0;
                }
            } while (remaining != 0);
            DosClose(handle);
            buffer_length[sample_slot] = load_length;
            SampleResident[sample_slot] = (short)id;
        } else {
            return -1;
        }
    }
    BufferPlaying[sample_buffer] = sample_slot;
    return sample_slot;
}
