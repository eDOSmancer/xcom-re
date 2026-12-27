#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

/*
 * @0001f1a0: returns the length of the file called name, with no prefix
 * added. If the file cannot be opened it prints a message, waits for a key
 * and exits with code 0. The original passes the path itself as the
 * format string of printf.
 */
long get_file_length(char *name)
{
    char path[60] = {0};
    FILE *fp;
    long length;

    strcat(path, name);
    fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(path);
        getch();
        exit(0);
    }
    length = filelength(fileno(fp));
    fclose(fp);
    return length;
}
