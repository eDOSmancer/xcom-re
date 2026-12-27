#include <string.h>
#include "game.h"

/*
 * @00010650: build a file path in path: copy name, then put ext in place of
 * the extension of the file name (after the last '\\' or ':'), or append it
 * when the file name has no '.'.
 */
void build_file_path(char *path, const char *name, const char *ext)
{
    char *file;
    char *dot;

    strcpy(path, name);
    file = strrchr(path, '\\');
    if (file == NULL) {
        file = strrchr(path, ':');
    }
    if (file == NULL) {
        file = path;
    }
    dot = strchr(file, '.');
    if (dot == NULL) {
        strcat(path, ext);
    } else {
        strcpy(dot, ext);
    }
}
