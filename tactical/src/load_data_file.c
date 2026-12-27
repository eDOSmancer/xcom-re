#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

/*
 * @000335d0: read the whole file called name, in the directory data_dir,
 * into buffer. Returns 1 if it was read, 0 if it could not be opened or was
 * not read in full. Messages go to the screen and wait for a key.
 */
short load_data_file(void *buffer, char *name)
{
    char path[64];
    FILE *file;
    long length;

    strcpy(path, data_dir);
    strcat(path, name);
    file = fopen(path, "rb");
    if (file == NULL) {
        printf("cannot open ");
        printf(path);
        printf("\n");
        perror("error=");
        getch();
        return 0;
    }
    length = filelength(fileno(file));
    last_file_size = length;
    if (fread(buffer, 1, length, file) != last_file_size) {
        printf("couldnt read ");
        printf(path);
        printf("\n");
        getch();
        return 0;
    }
    if (fclose(file) != 0) {
        printf("cannot close ");
        printf(path);
        printf("\n");
        perror("error=");
        getch();
    }
    return 1;
}
