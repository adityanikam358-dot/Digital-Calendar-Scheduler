/* ============================================================
   calendar.c
   Date arithmetic helpers and the month-grid display, including
   markers for "today", days with events, and holidays.
   ============================================================ */

#include "../include/common.h"
#include "../include/calendar.h"
#include "../include/event.h"

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

/* 0 = Sunday ... 6 = Saturday */
int dayOfWeek(int day, int month, int year) {
    struct tm t = {0};
    t.tm_year = year - 1900;
    t.tm_mon  = month - 1;
    t.tm_mday = day;
    t.tm_hour = 12;               /* avoid DST edge-case shifts */
    time_t tt = mktime(&t);
    struct tm *res = localtime(&tt);
    return res->tm_wday;
}

void getToday(int *d, int *m, int *y) {
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    *d = lt->tm_mday;
    *m = lt->tm_mon + 1;
    *y = lt->tm_year + 1900;
}

int isValidDate(int d, int m, int y) {
    if (y < 1970 || y > 2200) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1 || d > daysInMonth(m, y)) return 0;
    return 1;
}

const char *monthName(int m) {
    static const char *names[] = {
        "January","February","March","April","May","June",
        "July","August","September","October","November","December"
    };
    if (m < 1 || m > 12) return "Invalid";
    return names[m - 1];
}

/* Returns 1 and (optionally) fills nameOut if the date is a holiday. */
int isHoliday(int d, int m, int y, char *nameOut) {
    for (int i = 0; i < holidayCount; i++) {
        if (holidays[i].day == d && holidays[i].month == m &&
            (holidays[i].year == 0 || holidays[i].year == y)) {
            if (nameOut) strcpy(nameOut, holidays[i].name);
            return 1;
        }
    }
    return 0;
}

void printMonthCalendar(int month, int year) {
    int td, tm_, ty;
    getToday(&td, &tm_, &ty);

    printf("\n            %s %d\n", monthName(month), year);

    const char *hdr[] = {"Su","Mo","Tu","We","Th","Fr","Sa"};
    for (int i = 0; i < 7; i++) printf("%-6s", hdr[i]);
    printf("\n");

    int firstDow  = dayOfWeek(1, month, year);
    int totalDays = daysInMonth(month, year);

    int col = 0;
    for (int i = 0; i < firstDow; i++) {
        printf("%-6s", "");
        col++;
    }

    for (int d = 1; d <= totalDays; d++) {
        int isToday = (d == td && month == tm_ && year == ty);
        int hasEv   = hasEvent(d, month, year);
        int isHol   = isHoliday(d, month, year, NULL);

        char sfx[3] = {0, 0, 0};
        int  si = 0;
        if (hasEv) sfx[si++] = '*';
        if (isHol) sfx[si++] = 'H';

        char cell[16];
        if (isToday)
            snprintf(cell, sizeof(cell), "[%d]%s", d, sfx);
        else
            snprintf(cell, sizeof(cell), "%d%s", d, sfx);

        printf("%-6s", cell);

        col++;
        if (col == 7) { printf("\n"); col = 0; }
    }
    if (col != 0) printf("\n");

    printf("\nLegend: [ ] today   *  has event(s)   H  holiday\n");
}

void viewCalendarMenu(void) {
    int td, tm_, ty;
    getToday(&td, &tm_, &ty);

    int month = readInt("Enter month (1-12) [0 = current month]: ", 0, 12);
    int year;
    if (month == 0) {
        month = tm_;
        year  = ty;
    } else {
        year = readInt("Enter year (e.g. 2026): ", 1970, 2200);
    }
    printMonthCalendar(month, year);
}
