/* Files by their DOS names: `\` or `/`, any case. New files get the name in upper case, as DOS gave it. */
#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include "host.h"

#define HANDLES 16

/* the name under which the file exists, or would be made; 0 when it does not exist */
static int real_name(char *out, size_t size, const char *name)
{
    char part[256];
    size_t used = 0;
    int found = 1;

    if (isalpha((unsigned char)name[0]) && name[1] == ':')
        name += 2;                              /* the drive is the game folder */
    out[0] = 0;
    while (*name) {
        size_t n = strcspn(name, "\\/");
        DIR *dir;
        struct dirent *e;

        if (n == 0) {
            name++;
            continue;
        }
        if (n >= sizeof part || used + n + 2 > size)
            return 0;
        memcpy(part, name, n);
        part[n] = 0;
        name += n;
        dir = found ? opendir(used ? out : ".") : NULL;
        found = 0;
        if (used)
            out[used++] = '/';
        if (!strcmp(part, ".") || !strcmp(part, ".."))
            found = 1;
        while (dir && !found && (e = readdir(dir)) != NULL)
            if (!strcasecmp(e->d_name, part)) {
                strcpy(part, e->d_name);
                found = 1;
            }
        if (dir)
            closedir(dir);
        for (size_t i = 0; i < n; i++)
            out[used++] = found ? part[i] : toupper((unsigned char)part[i]);
        out[used] = 0;
    }
    return found && used;
}

FILE *dos_fopen(const char *name, const char *mode)
{
    char path[1024];
    int exists = real_name(path, sizeof path, name);
    FILE *f = exists || mode[0] != 'r' ? fopen(path, mode) : NULL;

    if (getenv("XCOM_FILES"))
        fprintf(stderr, "open %s %s%s\n", name, mode, f ? "" : ": failed");
    return f;
}

int dos_stat(const char *name, struct stat *st)
{
    char path[1024];

    return real_name(path, sizeof path, name) ? stat(path, st) : -1;
}

/* the small DOS file functions of the sound module: handles are numbers from 1, 0 is a failure */
static FILE *handles[HANDLES];

int DosOpen(const char *name, const char *mode)
{
    (void)mode;
    for (int i = 1; i < HANDLES; i++)
        if (!handles[i])
            return (handles[i] = dos_fopen(name, "rb")) ? i : 0;
    return 0;
}

int DosClose(int handle)
{
    if (handle > 0 && handle < HANDLES && handles[handle]) {
        fclose(handles[handle]);
        handles[handle] = NULL;
    }
    return 0;
}

int DosSeek(int handle, long offset, int whence)
{
    fseek(handles[handle], offset, whence);
    return ftell(handles[handle]);
}

int DosRead(void *buffer, int length, int handle)
{
    return fread(buffer, 1, length, handles[handle]);
}
