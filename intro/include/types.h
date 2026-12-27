/* Shared structs, enums and typedefs. */

#ifndef NULL
#define NULL ((void *)0)
#endif

#include <stdio.h>
#include <i86.h>

#pragma pack(1)
/* from flic.c */
struct FLIENTRY {
    char Name[30];
    short FadeIn;
    short FadeOut;
    short FrameHold;
    short LoopCount;
    short Tune;
    short Jiffy;
}; /* 42 bytes */

/* from flic.c */
struct FrameHeader {
    unsigned long Size;
    unsigned short Magic;
    unsigned short Chunks;
    unsigned char Expand[8];
}; /* 16 bytes */

/* from flic.c */
struct FLIheader {
    unsigned long Length;
    unsigned short Magic;
    unsigned short Frames;
    unsigned short Width;
    unsigned short Height;
    unsigned short Depth;
    unsigned short Flags;
    unsigned short Speed;
    unsigned long Next;
    unsigned long Frit;
    unsigned char Expand[102];
}; /* 128 bytes */

/* from flic.c */
struct ChunkHeader {
    unsigned long Size;
    unsigned short Type;
}; /* 6 bytes */

/* from flic.c */
struct SOUNDENTRY {
    signed char FlicNum;
    unsigned short FrameNum;
    short FxNum;
}; /* 5 bytes */

/* from newsound.c */
typedef struct {
    char *sound;
    unsigned short sndlen;
    short *IsPlaying;
    short frequency;
} SNDSTRUC; /* 12 bytes */

/* from newsound.c */
typedef struct {
    unsigned int edi;
    unsigned int esi;
    unsigned int ebp;
    unsigned int Res;
    unsigned int ebx;
    unsigned int edx;
    unsigned int ecx;
    unsigned int eax;
    unsigned short Flags;
    unsigned short es;
    unsigned short ds;
    unsigned short fs;
    unsigned short gs;
    unsigned short ip;
    unsigned short cs;
    unsigned short sp;
    unsigned short ss;
} RMC_BLK; /* 50 bytes */

/* from newsound.c */
struct CONFIG {
    unsigned short Card;
    unsigned short BasePort;
    unsigned short Irq;
    unsigned short Dma;
    unsigned short MusicCard;
    unsigned short Reserved1;
    unsigned short Reserved2;
}; /* 14 bytes */

/* from newsound.c */
struct PATCH {
    short FxNum;
    char *Name;
    char Num;
}; /* 7 bytes */
#pragma pack()
