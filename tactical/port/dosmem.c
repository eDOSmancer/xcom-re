/* flags: -4r -ox -s */
#include "hw_screen.h"

#define NULL ((void *)0)

/* DOS memory below 1 MB for the sound driver, through DPMI (int 31h) */

#define DPMI_ALLOC_DOS_MEMORY   0x100   /* bx paragraphs; dx selector */
#define DPMI_SEGMENT_BASE       0x006   /* bx selector; cx:dx linear address */
#define PARAGRAPH_BITS          4       /* 16 bytes */

/*
 * @0004ae24: get `bytes` bytes of DOS memory. Gives its linear address, or
 * NULL if DPMI refuses. *selector is set to the high word of the address
 * (0 on failure).
 * original bug: the caller is meant to get the selector of the block, but
 * what is stored is the high word of its linear address, which is 0 for
 * memory below 1 MB.
 */
void *AllocDosMem(int bytes, unsigned short *selector)
{
    unsigned long answer;
    unsigned long address;

    if (dpmi_call(DPMI_ALLOC_DOS_MEMORY,
            (unsigned int)(bytes + 15) >> PARAGRAPH_BITS, &answer) != 0
        || dpmi_call(DPMI_SEGMENT_BASE, answer & 0xffff, &address) != 0) {
        *selector = 0;
        return NULL;
    }
    *selector = address >> 16;
    return (void *)address;
}
