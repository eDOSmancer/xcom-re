#include <conio.h>
#include <io.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include "game.h"

/*
 * @00022c80: read a whole data file into a block of memory allocated for
 * it. The name is appended to the prefix in data_dir. Returns the block,
 * or NULL after an error, which is reported with a message and a wait for a
 * key. The original passes the path itself as the format string of cprintf.
 */
void *load_data_block(char *name)
{
    char path[44]; /* room for the prefix and the name */
    FILE *fp;
    void *block;

    strcpy(path, data_dir);
    strcat(path, name);
    fp = fopen(path, "rb");
    if (fp == NULL) {
        cprintf("cannot open ");
        cprintf(path);
        cprintf("\n");
        getch();
        return NULL;
    }
    last_file_size = filelength(fileno(fp));
    block = _nmalloc(last_file_size);
    if (block == NULL) {
        cprintf("couldnt allocate memory for ");
        cprintf(path);
        cprintf("\n");
        getch();
        fclose(fp);
        return NULL;
    }
    if (fread(block, 1, last_file_size, fp) != last_file_size) {
        cprintf("couldnt read ");
        cprintf(path);
        cprintf("\n");
        getch();
        return NULL;
    }
    fclose(fp);
    return block;
}
