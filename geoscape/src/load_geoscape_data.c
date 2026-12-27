#include <conio.h>
#include <malloc.h>
#include <stdlib.h>
#include "game.h"

/*
 * @00021fa0: load the picture, font and data files of the geoscape, then
 * allocate its tables. last_file_size gets the size of each table before it is
 * allocated. If a table cannot be allocated, the program names it, waits for a
 * key and exits. The allocation of the 0xfa10 block is not checked.
 */
void load_geoscape_data(void)
{
    long size;

    interwin_data = load_data_block("geodata/interwin.dat");
    geobord_picture = load_data_block("geograph/geobord.scr");
    texture_data = load_data_block("geograph/texture.dat");
    picture_buffer = _nmalloc(0xfa10);
    graphs_pictures = load_data_block("geograph/graphs.spk");
    basebits_pictures = load_data_block("geograph/basebits.pck");
    basebits_table = load_data_block("geograph/basebits.tab");
    mode_palettes = load_data_block("geodata/palettes.dat");
    palette_sets = load_data_block("geodata/backpals.dat");
    bigobs_pictures = load_data_block("units/bigobs.pck");
    bigobs_table = load_data_block("units/bigobs.tab");
    inticon_data = load_data_block("geograph/inticon.pck");
    inticon_table = load_data_block("geograph/inticon.tab");
    small_font = load_data_block("geodata/smallset.dat");
    big_glyphs = load_data_block("geodata/biglets.dat");
    world_recs = load_data_block("geodata/world.dat");
    kind_table = load_data_block("geodata/obdata.dat");
    cos_table = load_data_block("geodata/cos.dat");
    size = 0x3e8;
    sine_table = load_data_block("geodata/sine.dat");
    last_file_size = size;
    location = _nmalloc(size);
    if (location == NULL) {
        cprintf("couldnt allocate location");
        getch();
        exit(0);
    }
    size = 0x1450;
    last_file_size = size;
    craftlist = _nmalloc(size);
    if (craftlist == NULL) {
        cprintf("couldnt allocate craftlist");
        getch();
        exit(0);
    }
    size = 0x4268;
    last_file_size = size;
    soldierlist = _nmalloc(size);
    if (soldierlist == NULL) {
        cprintf("couldnt allocate soldierlist");
        getch();
        exit(0);
    }
    size = 0x920;
    last_file_size = size;
    baselist = _nmalloc(size);
    if (baselist == NULL) {
        cprintf("couldnt allocate baselist");
        getch();
        exit(0);
    }
    size = 0xb4;
    last_file_size = size;
    lease = _nmalloc(size);
    if (lease == NULL) {
        cprintf("couldnt allocate lease");
        getch();
        exit(0);
    }
    size = 0x2a0;
    last_file_size = size;
    alien_missions = _nmalloc(size);
    if (alien_missions == NULL) {
        cprintf("couldnt allocate alien_missions");
        getch();
        exit(0);
    }
    size = 0x900;
    last_file_size = size;
    baseprojects = _nmalloc(size);
    if (baseprojects == NULL) {
        cprintf("couldnt allocate baseprojects");
        getch();
        exit(0);
    }
    size = 0xaf0;
    last_file_size = size;
    baseproduct = _nmalloc(size);
    if (baseproduct == NULL) {
        cprintf("couldnt allocate baseproduct");
        getch();
        exit(0);
    }
    size = 0x320;
    last_file_size = size;
    transfer = _nmalloc(size);
    if (transfer == NULL) {
        cprintf("couldnt allocate transfer");
        getch();
        exit(0);
    }
    size = 0x258;
    last_file_size = size;
    alienstore = _nmalloc(size);
    if (alienstore == NULL) {
        cprintf("couldnt allocate alienstore");
        getch();
        exit(0);
    }
    size = 0x1ef;
    last_file_size = size;
    alienknowledge = _nmalloc(size);
    if (alienknowledge == NULL) {
        cprintf("couldnt allocate alienknowledge");
        getch();
        exit(0);
    }
    size = 0x238;
    last_file_size = size;
    interdata = _nmalloc(size);
    if (interdata == NULL) {
        cprintf("couldnt allocate interdata");
        getch();
        exit(0);
    }
}
