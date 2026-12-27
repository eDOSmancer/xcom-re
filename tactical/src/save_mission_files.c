#include <conio.h>
#include <stdio.h>
#include "game.h"

/*
 * @0002b990: write the six mission files and the option block. Each file
 * is opened for writing; if that fails a message is printed and the write
 * goes on with the NULL file, as the original does. Each file gets a
 * message and a wait for a key if it cannot be fully written. The file
 * names are copied into local arrays first.
 */
void save_mission_files(void)
{
    char unitpos_name[38] = "missdat/unitpos.dat";
    char uniref2_name[38] = "missdat/uniref2.dat";
    char mission2_name[38] = "missdat/mission2.dat";
    char obpos2_name[38] = "missdat/obpos2.dat";
    char code_name[38] = "missdat/code.dat";
    char option_name[39] = "missdat/option.dat";
    FILE *fp;
    int code_value;

    code_value = 1;

    fp = fopen(unitpos_name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(unitpos_name);
        getch();
    }
    if (fwrite(entries, 14, 80, fp) != 80) {
        printf("couldnt write ");
        printf(unitpos_name);
        getch();
    }
    fclose(fp);

    fp = fopen(uniref2_name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(uniref2_name);
        getch();
    }
    if (fwrite(battle_units, 124, 80, fp) != 80) {
        printf("couldnt write ");
        printf(uniref2_name);
        getch();
    }
    fclose(fp);

    fp = fopen(mission2_name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(mission2_name);
        getch();
    }
    if (fwrite(&mission_state, sizeof(mission_state), 1, fp) != 1) {
        printf("couldnt write ");
        printf(mission2_name);
        getch();
    }
    fclose(fp);

    fp = fopen(obpos2_name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(obpos2_name);
        getch();
    }
    if (fwrite(key_slots, 16, 170, fp) != 170) {
        printf("couldnt write ");
        printf(obpos2_name);
        getch();
    }
    fclose(fp);

    fp = fopen(code_name, "wb");
    if (fp == NULL) {
        printf("cannot open ");
        printf(code_name);
        getch();
    }
    if (fwrite(&code_value, 2, 1, fp) != 1) {
        printf("couldnt write ");
        printf(code_name);
        getch();
    }
    fclose(fp);

    option_words[0] = scroll_speed;
    option_words[1] = move_speed;
    option_words[2] = xcom_move_speed;
    option_words[3] = alien_move_speed;
    option_words[4] = fire_speed;
    option_words[5] = scroll_type;
    save_block_to_file(option_name, option_words, sizeof(option_words));
}
