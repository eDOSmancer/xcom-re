#include "game.h"

#define TEXTS 973            /* strings in a language file */
#define SCREEN_WIDTH 320
#define PICTURE_X 256
#define PICTURE_WIDTH 64
#define PICTURE_HEIGHT 154

/*
 * @00016290: load the strings and the background picture of the language
 * chosen by settings.language (0 English, 1 German, 2 French). The strings of
 * the text file are indexed from game_text; the picture is copied to
 * the second buffer at x = 256. English has no picture of its own.
 */
void load_language_files(void)
{
    char file_name[18] = "geodata/lang1.dat";
    char *text;
    short index;
    short row;
    short col;
    unsigned char *dst;
    unsigned char *src;

    if (settings.language == 0) {
        language_text = load_data_block("geodata/english.dat");
    } else if (settings.language == 1) {
        language_text = load_data_block("geodata/german.dat");
    } else if (settings.language == 2) {
        language_text = load_data_block("geodata/french.dat");
    }
    text = language_text;
    game_text[0] = text;
    game_text[1] = text;
    for (index = 2; index < TEXTS; index++) {
        while (*text != '\0') {
            text++;
        }
        text++;

        game_text[index] = text;
    }
    if (settings.language != 0) {
        if (settings.language == 2) {
            file_name[12] = '2';
        }
        load_data_file(shadow_screen, file_name);
        dst = geobord_picture + PICTURE_X;
        src = shadow_screen;
        for (row = 0; row < PICTURE_HEIGHT; row++) {
            for (col = 0; col < PICTURE_WIDTH; col++) {
                *dst++ = *src++;
            }
            dst += SCREEN_WIDTH - PICTURE_WIDTH;
        }
    }
}
