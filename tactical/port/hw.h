/*
 * What C cannot say: reading and writing ports, the interrupt flag and DOS and
 * BIOS calls. Each is one short primitive; everything else in port/ is plain C.
 */
#ifndef PORT_HW_H
#define PORT_HW_H

void outb(int port, int value);
#pragma aux outb = "out dx, al" parm [edx] [eax] modify exact [];

unsigned char inb(int port);
#pragma aux inb = "in al, dx" parm [edx] value [al] modify exact [al];

void interrupts_off(void);
#pragma aux interrupts_off = "cli" modify exact [];

void interrupts_on(void);
#pragma aux interrupts_on = "sti" modify exact [];

typedef void (__interrupt __far *INTERRUPT_HANDLER)();

/* DOS functions 35h and 25h: read and set an interrupt vector */
INTERRUPT_HANDLER dos_vector(int number);
#pragma aux dos_vector = "push es" "mov ah, 35h" "int 21h" "mov dx, es" \
    "pop es" parm [eax] value [dx ebx] modify [eax ebx edx];

void set_dos_vector(int number, INTERRUPT_HANDLER handler);
#pragma aux set_dos_vector = "push ds" "mov ds, cx" "mov ah, 25h" \
    "int 21h" "pop ds" parm [eax] [cx edx] modify [eax];

/* BIOS function 2 of int 1Ah: the clock chip; hours << 24 | minutes << 16 |
   seconds << 8, each in BCD */
unsigned long clock_time(void);
#pragma aux clock_time = "mov ah, 2" "int 1ah" "mov ax, cx" "shl eax, 16" \
    "mov ah, dh" "mov al, 0" value [eax] modify [ecx edx];

/* DOS function 2Dh: set the time of day; hour_minute = hour << 8 | minute */
void set_dos_time(int hour_minute, int second_hundredth);
#pragma aux set_dos_time = "mov ah, 2dh" "int 21h" parm [ecx] [edx] \
    modify [eax];

#endif
