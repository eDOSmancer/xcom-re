/*
 * Extra primitives of the screen group: what C cannot say. Each is one
 * short instruction or call; everything else stays plain C.
 */
#ifndef PORT_HW_SCREEN_H
#define PORT_HW_SCREEN_H

#include "hw.h"

/* BIOS video call (int 10h); the argument is ax, for example 0013h */
void bios_video(int ax);
#pragma aux bios_video = "int 10h" parm [eax] modify [eax ebx ecx edx];

/* mouse driver (int 33h) function 0: reset; -1 if there is a driver */
short mouse_reset(void);
#pragma aux mouse_reset = "xor eax, eax" "int 33h" value [ax] \
    modify [eax ebx ecx edx];

/* mouse driver functions 7 and 8: limits of the pointer, in pixels */
void mouse_range(int function, int low, int high);
#pragma aux mouse_range = "int 33h" parm [eax] [ecx] [edx] \
    modify [eax ebx ecx edx];

/* mouse driver function 3: what the driver reports, in the order bx, cx, dx */
struct mouse_reply {
    unsigned short buttons;
    unsigned short x;
    unsigned short y;
};
void mouse_status(struct mouse_reply *reply);
#pragma aux mouse_status = "mov eax, 3" "int 33h" "mov [esi], bx" \
    "mov [esi + 2], cx" "mov [esi + 4], dx" parm [esi] \
    modify [eax ebx ecx edx];

/*
 * DPMI service (int 31h). Gives 0 if it worked and -1 if the carry flag came
 * back set. The dx of the answer goes to the low half of *answer, the cx to
 * the high half.
 */
int dpmi_call(int function, int bx, unsigned long *answer);
#pragma aux dpmi_call = "int 31h" "sbb eax, eax" "mov [esi], dx" \
    "mov [esi + 2], cx" parm [eax] [ebx] [esi] value [eax] \
    modify [ebx ecx edx];

/* make es the same as ds again, as the code of the game expects in its
   string instructions */
void es_from_ds(void);
#pragma aux es_from_ds = "push ds" "pop es" modify exact [es];

/*
 * Calling convention of an internal helper of the original that takes its
 * arguments in ax and bx and gives its answer in ax (not a pragma with
 * code: it only says where the arguments are).
 */
#pragma aux fixed_multiply parm [eax] [ebx] value [eax] modify [edx];

#endif
