#include "game.h"

#define ROW_WIDTH 32            /* pixels in a row of the tile */
#define NEXT_ROW 288            /* from its end to the next one: 320 - 32 */
#define END_OF_SCRIPT 0xff
#define SKIP 0xfe               /* the next byte is a count of pixels */
#define DARKEST 15
#define HALF 16

/* n pixels are left out */
#define SKIP_PIXELS(n) \
    dest += (n / ROW_WIDTH) * 320; \
    dest += n % ROW_WIDTH; \
    row += n / ROW_WIDTH; \
    x += n % ROW_WIDTH; \
 \
    if (x >= ROW_WIDTH) { \
        x -= ROW_WIDTH; \
        row++; \
        dest += NEXT_ROW; \
    }

/* after a pixel: dest is on the next one already */
#define COUNT_PIXEL \
    x++; \
    if (x == ROW_WIDTH) { \
        dest += NEXT_ROW; \
        row++; \
        x = 0; \
    }

/*
 * @0003e810: draw the rows first_row to last_row - 1 of a tile, 32 pixels
 * wide, at dest, darker by shade (0 to 16, 16 is black). The script starts
 * with the number of its first row; then each byte is a pixel, SKIP and a
 * count, or the end. top is the row of the tile that belongs to dest.
 */
void shade_script_tile(unsigned char *dest, unsigned char *script,
        short shade, short first_row, short last_row, short top)
{
    short row;
    short x;
    short code = 0;
    short count;
    short code_low;
    int start;

    if (first_row < last_row) {
        start = *script;
        dest += start * 320;
        row = start;
        script++;
        dest -= top * 320;
        x = 0;
        while (row < first_row) {
            code = *script++;
            if (code == END_OF_SCRIPT) {
                break;
            }
            if (code == SKIP) {
                code = *script++;
                SKIP_PIXELS(code);
            } else {
                x++;
                dest++;
                if (x == ROW_WIDTH) {
                    row++;
                    dest += NEXT_ROW;
                    x = 0;
                }
            }
        }
        if (code != END_OF_SCRIPT) {
            if (shade < 16 && shade > 0) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        code_low = code % 16;
                        if (code_low + shade > DARKEST) {
                            code = DARKEST;
                        } else {
                            code += shade;
                        }
                        *dest++ = code;
                        COUNT_PIXEL
                    }
                }
            } else if (shade >= 16) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        *dest++ = DARKEST;
                        COUNT_PIXEL
                    }
                }
            } else {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        *dest++ = code;
                        COUNT_PIXEL
                    }
                }
            }
        }
    }
}


/*
 * @0003eb60: shade_script_tile for the right half of the tile only.
 */
void shade_script_tile_right(unsigned char *dest, unsigned char *script,
        short shade, short first_row, short last_row, short top)
{
    short row;
    short x;
    short code = 0;
    short count;
    short code_low;
    int start;

    if (first_row < last_row) {
        start = *script;
        dest += start * 320;
        row = start;
        script++;
        dest -= top * 320;
        x = 0;
        while (row < first_row) {
            code = *script++;
            if (code == END_OF_SCRIPT) {
                break;
            }
            if (code == SKIP) {
                code = *script++;
                SKIP_PIXELS(code);
            } else {
                x++;
                dest++;
                if (x == ROW_WIDTH) {
                    row++;
                    dest += NEXT_ROW;
                    x = 0;
                }
            }
        }
        if (code != END_OF_SCRIPT) {
            if (shade < 16 && shade > 0) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x >= HALF) {
                            code_low = code % 16;
                            if (code_low + shade > DARKEST) {
                                code = DARKEST;
                            } else {
                                code += shade;
                            }
                            *dest++ = code;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            } else if (shade >= 16) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x >= HALF) {
                            *dest++ = DARKEST;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            } else {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x >= HALF) {
                            *dest++ = code;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            }
        }
    }
}


/*
 * @0003eec0: shade_script_tile for the left half of the tile only.
 */
void shade_script_tile_left(unsigned char *dest, unsigned char *script,
        short shade, short first_row, short last_row, short top)
{
    short row;
    short x;
    short code = 0;
    short count;
    short code_low;
    int start;

    if (first_row < last_row) {
        start = *script;
        dest += start * 320;
        row = start;
        script++;
        dest -= top * 320;
        x = 0;
        while (row < first_row) {
            code = *script++;
            if (code == END_OF_SCRIPT) {
                break;
            }
            if (code == SKIP) {
                code = *script++;
                SKIP_PIXELS(code);
            } else {
                x++;
                dest++;
                if (x == ROW_WIDTH) {
                    row++;
                    dest += NEXT_ROW;
                    x = 0;
                }
            }
        }
        if (code != END_OF_SCRIPT) {
            if (shade < 16 && shade > 0) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x < HALF) {
                            code_low = code % 16;
                            if (code_low + shade > DARKEST) {
                                code = DARKEST;
                            } else {
                                code += shade;
                            }
                            *dest++ = code;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            } else if (shade >= 16) {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x < HALF) {
                            *dest++ = DARKEST;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            } else {
                while (*script != END_OF_SCRIPT && row < last_row) {
                    code = *script++;
                    if (code == SKIP) {
                        count = *script++;
                        SKIP_PIXELS(count);
                    } else {
                        if (x < HALF) {
                            *dest++ = code;
                        } else {
                            dest++;
                        }
                        COUNT_PIXEL
                    }
                }
            }
        }
    }
}
