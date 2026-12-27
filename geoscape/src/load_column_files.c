#include "game.h"

#define PATH_LEN 120 /* room for a file name with its path */

/*
 * @00010720: load the two files of a font, name.off into offsets and
 * name.mcc into data, and note its height. Returns -1 if a file cannot be
 * read, 0 otherwise.
 */
int load_font_files(const char *name, int *offsets, unsigned char *data,
    int font)
{
    char off_path[PATH_LEN];
    char mcc_path[PATH_LEN];

    build_file_path(off_path, name, ".off");
    build_file_path(mcc_path, name, ".mcc");
    font_table[font].offsets = offsets;
    font_table[font].data = data;
    if (read_whole_file(font_table[font].offsets, off_path) == -1) {
        return -1;
    }
    if (read_whole_file(font_table[font].data, mcc_path) == -1) {
        return -1;
    }
    font_table[font].height = font_max_height(font);
    return 0;
}
