#include <string.h>

#include "game.h"

/*
 * @00028060: load background picture number picture, the file
 * geograph/backNN.scr with two digits, into picture_buffer. Nothing happens
 * when that picture is already the last one loaded. The string at
 * dir_arg is copied to data_dir on the way.
 */
void load_background_picture(short picture)
{
    char name[20] = "geograph/back00.scr";

    if (picture != loaded_picture) {
        loaded_picture = picture;
        name[13] = '0' + picture / 10;
        name[14] = '0' + picture % 10;
        strcpy(data_dir, dir_arg);
        load_data_file(picture_buffer, name);
    }
}
