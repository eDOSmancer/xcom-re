/*
 * The original program (a DOS/4G "LE" file) is read from the player's own copy
 * and all its objects are put at their original addresses, as the DOS extender
 * did. The game's variables are linker symbols with those addresses, so its
 * tables, texts and start values are where the sources expect them. The code
 * object is loaded too, because some constants lie in it, but it cannot run.
 */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include "host.h"

FILE *dos_fopen(const char *name, const char *mode);

#define PAGE            4096u
#define LE_PAGE_SIZE    0x28
#define LE_LAST_PAGE    0x2c
#define LE_OBJECTS      0x40            /* offset of the object table */
#define LE_OBJECT_COUNT 0x44
#define LE_PAGE_MAP     0x48
#define LE_FIXUP_PAGES  0x68
#define LE_FIXUPS       0x6c
#define LE_PAGE_COUNT   0x14
#define LE_DATA_PAGES   0x80

struct object { uint32_t size, base, flags, first_page, page_count, unused; };

/* the interrupt vectors at address 0, as DOSBox-X sets them: vector 0 and 6 to the BIOS, 1 to 4 to DOS */
static unsigned char low_memory[1024] = {
    0x60, 0xca, 0x00, 0xf0, 0x0e, 0x00, 0x70, 0x00, 0x0e, 0x00, 0x70, 0x00, 0x0e, 0x00, 0x70, 0x00,
    0x0e, 0x00, 0x70, 0x00, 0x54, 0xff, 0x00, 0xf0, 0x60, 0xca, 0x00, 0xf0, 0x60, 0xca, 0x00, 0xf0,
};

static unsigned char *file;
static unsigned long file_bytes;

static uint32_t u32(unsigned long at)
{
    uint32_t v;

    if (at + 4 > file_bytes)
        fail("%s: damaged file", image_info.file);
    memcpy(&v, file + at, 4);
    return v;
}

static uint16_t u16(unsigned long at)
{
    return u32(at) & 0xffff;
}

/* memory at a fixed low address */
static void map_low(uint32_t base, uint32_t size)
{
    uint32_t start = base & ~(PAGE - 1);
    uint32_t end = (base + size + PAGE - 1) & ~(PAGE - 1);
    void *p = mmap((void *)start, end - start, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);

    if (p != (void *)start)
        fail("no memory at %#x (is vm.mmap_min_addr above 65536?)", start);
}

/* one page's fixups: places that hold an address or a relative distance */
static void fix_page(const struct object *objects, uint32_t page_base, unsigned long at, unsigned long end)
{
    while (at < end) {
        unsigned char kind = file[at], flags = file[at + 1];
        unsigned long list;
        int count = 1, object;
        uint32_t target = 0;

        at += 2;
        if (kind & 0x20)
            count = file[at++], list = 0;
        else
            list = at, at += 2;
        object = flags & 0x40 ? u16(at) : file[at];
        at += flags & 0x40 ? 2 : 1;
        if ((kind & 15) != 2) {
            target = flags & 0x10 ? u32(at) : u16(at);
            at += flags & 0x10 ? 4 : 2;
        }
        target += objects[object - 1].base;
        if (!list)
            list = at, at += 2 * count;
        for (int i = 0; i < count; i++) {
            uint32_t place = page_base + (int16_t)u16(list + 2 * i);

            if ((kind & 15) == 7)
                memcpy((void *)place, &target, 4);
            else if ((kind & 15) == 8)
                target -= place + 4, memcpy((void *)place, &target, 4), target += place + 4;
        }
    }
}

__attribute__((unused)) static void crashed(int number, siginfo_t *info, void *context)
{
    ucontext_t *c = context;
    unsigned long at = c->uc_mcontext.gregs[REG_EIP];

    fprintf(stderr, "%s: signal %d at %#lx, address %p%s\n", program_name, number, at, info->si_addr,
            at < 0x100000 ? " (a call into the original program's code)" : "");
    signal(number, SIG_DFL);
    raise(number);
}

void load_image(const char *program)
{
    FILE *f = dos_fopen(program, "rb");
    unsigned long h, sum = 0xcbf29ce4;
    struct object objects[8];
    uint32_t page, pages, count, data;

#ifndef __SANITIZE_ADDRESS__
    struct sigaction action = {.sa_sigaction = crashed, .sa_flags = SA_SIGINFO};

    sigaction(SIGSEGV, &action, NULL);
    sigaction(SIGFPE, &action, NULL);
#endif
    if (!f)
        fail("%s not found: start in a game folder", program);
    fseek(f, 0, SEEK_END);
    file_bytes = ftell(f);
    rewind(f);
    file = malloc(file_bytes);
    if (!file || fread(file, 1, file_bytes, f) != file_bytes)
        fail("%s: cannot read", program);
    fclose(f);
    for (unsigned long i = 0; i < file_bytes; i++)
        sum = (sum ^ file[i]) * 0x01000193 & 0xffffffff;
    if (file_bytes != image_info.bytes || sum != image_info.checksum)
        fail("%s is not the version these sources belong to", program);
    h = u32(0x3c);
    page = u32(h + LE_PAGE_SIZE);
    pages = u32(h + LE_PAGE_COUNT);
    count = u32(h + LE_OBJECT_COUNT);
    data = u32(h + LE_DATA_PAGES);
    if (memcmp(file + h, "LE", 2) || count > 8)
        fail("%s: not a DOS/4G program", program);
    memcpy(objects, file + h + u32(h + LE_OBJECTS), count * sizeof *objects);
    for (uint32_t i = 0; i < count; i++) {
        map_low(objects[i].base, objects[i].size);
        for (uint32_t k = 0; k < objects[i].page_count; k++) {
            const unsigned char *e = file + h + u32(h + LE_PAGE_MAP) + 4 * (objects[i].first_page - 1 + k);
            uint32_t number = e[0] << 16 | e[1] << 8 | e[2];
            uint32_t bytes = number == pages ? u32(h + LE_LAST_PAGE) : page;

            if (k * page + bytes > objects[i].size)
                bytes = objects[i].size - k * page;
            memcpy((void *)(objects[i].base + k * page), file + data + (number - 1) * page, bytes);
        }
    }
    for (uint32_t i = 0; i < count; i++)
        for (uint32_t k = 0; k < objects[i].page_count; k++) {
            unsigned long table = h + u32(h + LE_FIXUP_PAGES) + 4 * (objects[i].first_page - 1 + k);

            fix_page(objects, objects[i].base + k * page, h + u32(h + LE_FIXUPS) + u32(table),
                     h + u32(h + LE_FIXUPS) + u32(table + 4));
        }
    free(file);
    for (int i = 0; low_memory_pointers[i]; i++)
        if (*(void **)low_memory_pointers[i] == NULL)
            *(void **)low_memory_pointers[i] = low_memory;
    map_low((uint32_t)VGA, VGA_BYTES);
}
