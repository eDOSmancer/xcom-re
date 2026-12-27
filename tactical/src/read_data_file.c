#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

/*
 * @0001eba0: read the whole file called name, in the directory data_dir,
 * into buffer. Returns the file's length, or 0 if it could not be opened or
 * was not read in full. Messages go to the screen and wait for a key. After
 * a failed read the file is not closed.
 */
long read_data_file(void *buffer, char *name)
{
    char path[64]; /* folder name plus file name */
    FILE *file;
    long length;

    strcpy(path, data_dir);
    strcat(path, name);
    file = fopen(path, "rb");
    if (file == NULL) {
        cprintf("cannot open ");
        cprintf(path);
        cprintf("\n");
        getch();
        return 0;
    }
    length = filelength(fileno(file));
    if (fread(buffer, 1, length, file) != length) {
        cprintf("couldnt read ");
        cprintf(path);
        cprintf("\n");
        getch();
        return 0;
    }
    fclose(file);
    return length;
}
