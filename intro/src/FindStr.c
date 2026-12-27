#include "game.h"

#define SEARCH_LIMIT    10000   /* bytes of si that are searched */
#define SKIP_AFTER_TAG  8       /* the 4-character tag, then 4 more bytes */

/*
 * @00010cf5: look for the four-character tag str in the first 10000 bytes
 * of si. Returns the position 8 bytes past the tag, or NULL if the tag is
 * not there.
 */
char *FindStr(unsigned char *si, char *str)
{
    int i;

    for (i = 0; i < SEARCH_LIMIT; i++) {
        if (si[i] == str[0]) {
            if (si[i + 1] == str[1]) {
                if (si[i + 2] == str[2]) {
                    if (si[i + 3] == str[3]) {
                        return (char *)(si + i + SKIP_AFTER_TAG);
                    }
                }
            }
        }
    }
    return NULL;
}
