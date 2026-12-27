#include "game.h"

/* Months are counted from 0, weekdays too. */
#define FEBRUARY 1
#define APRIL 3
#define JUNE 5
#define SEPTEMBER 8
#define NOVEMBER 10
#define MONTHS 12
#define WEEK_DAYS 7

/*
 * @0002b6d0: moves the calendar one day on: week_day is the weekday,
 * game_day the day, game_month the month and game_year the year.
 * show_month_report is called when a new month starts.
 */
void advance_calendar(void)
{
    short new_month = 0;

    week_day++;
    if (week_day == WEEK_DAYS) {
        week_day = 0;
    }
    game_day++;
    if (game_day == 29) {
        if (game_month == FEBRUARY && game_year % 4 != 0) {
            game_day = 1;
            game_month++;
            new_month = 1;
        }
    } else if (game_day == 30) {
        /* Mistake of the original: this is (!year) % 4, which is never true,
         * so February has 31 days in a leap year. */
        if (game_month == FEBRUARY && !game_year % 4 != 0) {
            game_day = 1;
            game_month++;
            new_month = 1;
        }
    } else if (game_day == 31) {
        if (game_month == APRIL || game_month == JUNE
            || game_month == SEPTEMBER || game_month == NOVEMBER) {
            game_day = 1;
            game_month++;
            new_month = 1;
        }
    } else if (game_day == 32) {
        game_day = 1;
        game_month++;
        new_month = 1;
    }
    if (game_month == MONTHS) {
        game_month = 0;
        game_year++;
    }
    if (new_month != 0) {
        show_month_report();
    }
}
