#include "game.h"

/*
 * @00048d43: find a buffer to replace for a sample of priority p. First
 * a free buffer (Counters 0); then the first buffer whose priority is
 * higher (less important) than p; then one of equal priority. Returns
 * its index, or -1 if there is none.
 */
int GetLowerPriority(unsigned short p)
{
    int i;

    for (i = 0; NumBuffers > i; i++) {
        if (Counters[i] == 0) {
            return i;
        }
    }
    for (i = 0; NumBuffers > i; i++) {
        if (BufferPriorities[i] > p) {
            return i;
        }
    }
    for (i = 0; NumBuffers > i; i++) {
        if (BufferPriorities[i] == p) {
            return i;
        }
    }
    return -1;
}
