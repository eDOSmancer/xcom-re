#include <io.h>
#include <stdio.h>
#include <string.h>
#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

/*
 * @00045330: read the file "ufograph/bigob_NN.pck", in the directory
 * data_dir, where NN is n as two digits, into buffer. Returns 1 if the
 * file was read in full, 0 if it could not be opened or was not read in
 * full. The parameter n is reused for the result. No message is shown,
 * unlike load_data_file.
 */
short load_bigob_file(void *buffer, short n)
{
    char path[52];
    char prefix[16] = "ufograph/bigob_";
    char digits[3] = "00";
    FILE *file;
    int length;

    *digits = '0' + n / 10;
    digits[1] = '0' + n % 10;
    strcpy(path, data_dir);
    strcat(path, prefix);
    strcat(path, digits);
    strcat(path, ".pck");
    file = fopen(path, "rb");
    if (file == NULL) {
        n = 0;
    } else {
        length = filelength(fileno(file));
        last_file_size = length;
        n = (unsigned char)(last_file_size ==
                            fread(buffer, 1, length, file));
        fclose(file);
    }
    return n;
}
