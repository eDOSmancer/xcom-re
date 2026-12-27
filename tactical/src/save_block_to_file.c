#include <conio.h>
#include <stdio.h>
#include "game.h"

/*
 * @0001eb20: write count bytes from data to the file called name, then
 * close it. If the file cannot be created or not all bytes are written,
 * print a message with the name and wait for a key. The name is passed to
 * printf as the format string, as the original does.
 */
void save_block_to_file(char *name, void *data, size_t count)
{
    FILE *fp;

    fp = fopen(name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(name);
        getch();
        return;
    }
    if (fwrite(data, 1, count, fp) != count) {
        printf("error writing  ");
        printf(name);
        getch();
    }
    fclose(fp);
}
