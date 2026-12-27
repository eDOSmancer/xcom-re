#include <string.h>
#include "game.h"

#define TEXT_COUNT 183

/* Languages of the game text. */
#define ENGLISH 0
#define GERMAN 1
#define FRENCH 2

/*
 * @0002f9b0: build the directory prefix data_dir from dir_arg,
 * read the text file of the chosen language (english, german or french)
 * into language_file, and point game_text at its 183 strings.
 */
void load_language_text(void)
{
    char *p;
    short i;

    strcpy(data_dir, dir_arg);
    if (language == ENGLISH) {
        language_file = read_file_in_full("geodata/english2.dat");
    } else if (language == GERMAN) {
        language_file = read_file_in_full("geodata/german2.dat");
    } else if (language == FRENCH) {
        language_file = read_file_in_full("geodata/french2.dat");
    }
    p = language_file;
    for (i = 0; i < TEXT_COUNT; i++) {
        game_text[i] = p;
        for (; *p != '\0'; p++) {
        }
        p++;
    }
}
