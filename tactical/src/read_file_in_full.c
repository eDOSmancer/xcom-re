#include <conio.h>
#include <io.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

/*
 * @0001e9c0: read a whole file into a new block of memory. The name is
 * appended to the prefix in data_dir. On an error it prints a
 * message, waits for a key and ends the program (exit 0, or 1 when the
 * memory is missing). A failed close is only reported. The original
 * passes the path itself as the format string of printf.
 */
void *read_file_in_full(char *name)
{
    char path[62] = {0};
    FILE *fp;
    long length;
    void *buffer;

    strcpy(path, data_dir);
    strcat(path, name);
    fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(path);
        getch();
        exit(0);
    }
    length = filelength(fileno(fp));
    buffer = _nmalloc(length);
    if (buffer == NULL) {
        printf("couldnt allocate memory for ");
        printf(path);
        getch();
        exit(1);
    }
    if (fread(buffer, 1, length, fp) != length) {
        printf("couldnt read ");
        printf(path);
        getch();
        exit(0);
    }
    if (fclose(fp) != 0) {
        printf("cannot close ");
        printf(path);
        printf("\n");
        perror("error=");
        getch();
    }
    return buffer;
}
