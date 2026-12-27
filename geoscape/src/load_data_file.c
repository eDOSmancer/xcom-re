#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include "game.h"

/*
 * @00022de0: read a whole data file into buffer. The name is appended to
 * the prefix in data_dir. Returns 1 when all bytes were read. On an
 * error it prints a message, waits for a key and returns 0. The original
 * passes the path itself as the format string of cprintf.
 */
short load_data_file(void *buffer, char *name)
{
    char path[44]; /* room for the prefix and the name */
    FILE *fp;

    strcpy(path, data_dir);
    strcat(path, name);
    fp = fopen(path, "rb");
    if (fp == NULL) {
        cprintf("cannot open ");
        cprintf(path);
        cprintf("\n");
        getch();
        return 0;
    }
    last_file_size = filelength(fileno(fp));
    if (fread(buffer, 1, last_file_size, fp) != last_file_size) {
        cprintf("couldnt read ");
        cprintf(path);
        cprintf("\n");
        getch();
        return 0;
    }
    fclose(fp);
    return 1;
}
