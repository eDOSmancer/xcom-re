#include <string.h>
#include "game.h"

#define PARAGRAPH 16 /* DOS memory is handed out in blocks of 16 bytes */

/*
 * @0001e7e0: stores in last_file_length the length of the file name, with the
 * prefix in data_dir put before it, rounded up to a multiple of 16.
 * The result is not returned.
 */
void store_padded_file_length(char *name)
{
    char path[64];

    strcpy(path, data_dir);
    strcat(path, name);
    last_file_length = get_file_length(path);
    while ((last_file_length & (PARAGRAPH - 1)) != 0) {
        last_file_length++;
    }
}
